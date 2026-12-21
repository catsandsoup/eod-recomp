#!/usr/bin/env python3
"""Offline measurement aid for 1920x1080 mockups and headless captures.

Usage: python3 tools/paint_shop_pixel_check.py reference.jpg actual.png --layout base
Pixel and edge scores are diagnostic metrics, not acceptance decisions.
"""
import argparse
import json
import pathlib
import statistics
import struct
import subprocess
import tempfile
import zlib


def paeth(a, b, c):
    p = a + b - c
    distances = [abs(p - a), abs(p - b), abs(p - c)]
    return (a, b, c)[distances.index(min(distances))]


def image_rows(path):
    path = pathlib.Path(path)
    if path.suffix.lower() != ".png":
        with tempfile.TemporaryDirectory() as directory:
            converted = pathlib.Path(directory) / "image.png"
            subprocess.run(["/usr/bin/sips", "-s", "format", "png", str(path), "--out", str(converted)],
                           check=True, stdout=subprocess.DEVNULL)
            return image_rows(converted)
    data = path.read_bytes()
    position = 8
    compressed = bytearray()
    while position < len(data):
        length = struct.unpack_from(">I", data, position)[0]
        chunk = data[position + 4:position + 8]
        content = data[position + 8:position + 8 + length]
        position += 12 + length
        if chunk == b"IHDR":
            width, height, depth, color, _, _, interlace = struct.unpack(">IIBBBBB", content)
            if depth != 8 or color not in (2, 6) or interlace:
                raise ValueError("Expected noninterlaced 8-bit RGB or RGBA PNG")
        elif chunk == b"IDAT":
            compressed += content
    channels = {2: 3, 6: 4}[color]
    stride = width * channels
    raw = zlib.decompress(compressed)
    previous = bytearray(stride)
    rows = []
    for y in range(height):
        offset = y * (stride + 1)
        mode = raw[offset]
        row = bytearray(raw[offset + 1:offset + 1 + stride])
        if mode not in range(5):
            raise ValueError("Invalid PNG filter")
        if mode:
            for i in range(stride):
                left = row[i - channels] if i >= channels else 0
                up = previous[i]
                diagonal = previous[i - channels] if i >= channels else 0
                prediction = (0, left, up, (left + up) // 2)[mode] if mode < 4 else paeth(left, up, diagonal)
                row[i] = (row[i] + prediction) & 255
        rows.append(row)
        previous = row
    return width, height, channels, rows


def pixel(image, x, y):
    _, _, channels, rows = image
    return list(rows[y][x * channels:x * channels + 3])


def patch(image, x, y, radius=2):
    points = [pixel(image, px, py) for px in range(x-radius, x+radius+1)
              for py in range(y-radius, y+radius+1)]
    return [int(statistics.median(p[channel] for p in points)) for channel in range(3)]


def color_delta(a, b):
    return sum(abs(v-w) for v, w in zip(a, b)) / 3


def edge(image, axis, coordinate, across, radius=20):
    """Return strongest short-range edge near a nominal boundary.

    Uses multiple parallel scanlines and a two-pixel gradient; ambiguous
    texture edges or an absent panel can produce a false match.
    """
    scores = {}
    for p in range(coordinate-radius, coordinate+radius+1):
        pairs = [(pixel(image, x, p-2), pixel(image, x, p+2)) if axis == "y"
                 else (pixel(image, p-2, x), pixel(image, p+2, x)) for x in across]
        scores[p] = statistics.median(color_delta(a, b) for a, b in pairs)
    best = max(scores, key=lambda p: (scores[p], -abs(p-coordinate)))
    return {"coordinate": best, "contrast": round(scores[best], 2)}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("reference")
    parser.add_argument("actual")
    parser.add_argument("--layout", choices=["base", "garage", "library", "no-rail"], default="base")
    args = parser.parse_args()
    reference, actual = image_rows(args.reference), image_rows(args.actual)
    if reference[:2] != (1920, 1080) or actual[:2] != (1920, 1080):
        raise SystemExit("Both images must be exactly 1920 × 1080")
    samples = {"header": (6, 10), "nav": (6, 100), "footer": (32, 1052)}
    horizontal = {"header_bottom": (76, [88, 250, 960, 1500, 1900]),
                  "navigation_bottom": (130, [80, 240, 520, 960, 1460, 1900]),
                  "footer_top": (1020, [450, 720, 960, 1280, 1640, 1896])}
    vertical = {}
    if args.layout != "library":
        samples["dock"] = (36, 748)
        horizontal["dock_top"] = (738, [30, 800, 960, 1200, 1500, 1880])
        vertical["dock_left"] = (20, [756, 785, 800, 956, 1000])
    if args.layout in ("base", "garage"):
        samples["rail"] = (1542, 156)
        vertical["rail_left"] = (1512, [180, 240, 382, 500, 620, 700])
        vertical["rail_right"] = (1892, [180, 240, 382, 500, 620, 700])
        horizontal["rail_top"] = (146, [1540, 1580, 1650, 1750, 1850])
        horizontal["rail_bottom"] = (716, [1540, 1580, 1650, 1750, 1850])
    if args.layout == "library":
        vertical["right_inspector_left"] = (1178, [170, 270, 370, 550, 750])
    color_results = {}
    for name, (x, y) in samples.items():
        ref, act = patch(reference, x, y), patch(actual, x, y)
        color_results[name] = {"xy": [x, y], "reference_rgb": ref, "actual_rgb": act,
                               "max_channel_error": max(abs(a-b) for a, b in zip(ref,act)),
                               "mean_channel_error": round(color_delta(ref, act), 2)}
    geometry = {}
    for axis, boundaries in (("y", horizontal), ("x", vertical)):
        for name, (coordinate, across) in boundaries.items():
            ref = edge(reference, axis, coordinate, across)
            act = edge(actual, axis, coordinate, across)
            geometry[name] = {"nominal": coordinate, "axis": axis, "reference": ref,
                              "actual": act, "estimated_offset": act["coordinate"] - ref["coordinate"],
                              "ambiguous": min(ref["contrast"], act["contrast"]) < 5}
    result = {"layout": args.layout, "resolution": [1920,1080],
              "samples": color_results, "estimated_edges": geometry,
              "mean_panel_color_error": round(statistics.mean(v["mean_channel_error"] for v in color_results.values()),2),
              "max_panel_color_error": max(v["max_channel_error"] for v in color_results.values())}
    if args.layout == "base":
        result["palette_reference_rgb"] = [pixel(reference, 102+i*122, y) for y in (878,926,974) for i in range(12)]
        result["palette_actual_rgb_at_reference_centers"] = [pixel(actual, 102+i*122, y) for y in (878,926,974) for i in range(12)]
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
