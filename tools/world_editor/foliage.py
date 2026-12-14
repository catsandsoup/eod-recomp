"""Classify vegetation and sample the foliage brush."""

from __future__ import annotations

import math
import random
import re
from functools import lru_cache
from typing import TYPE_CHECKING

import numpy as np

import native_kit

if TYPE_CHECKING:
    from world_loader import TrackWorld, WorldModel, WorldObject

_VEGETATION_CATEGORIES = {"foliage", "vegetation", "plants", "trees", "shrubs"}
_PLANT_TEXTURE = re.compile(
    r"(?:[a-z]{1,4}-)?(?:g?trees?(?:w|wall)?|bush(?:es)?|reeds?|pines?|oaks?|palms?|ferns?|shrubs?)"
    r"(?:[-_]?\d+(?:[a-z]|mr2?)?)?"
)


@lru_cache(maxsize=512)
def _is_retail_plant_texture(texture: str) -> bool:
    name = texture.casefold().removesuffix(".tex")
    return name in {"an-trd04", "fencweed"} or _PLANT_TEXTURE.fullmatch(name) is not None


def matches_foliage(category: str, textures: list[str], *, retail: bool) -> bool:
    if not retail:
        return category.casefold() in _VEGETATION_CATEGORIES
    # Retail billboard and grass categories also contain crowds, fixtures, and road surfaces.
    return bool(textures) and all(_is_retail_plant_texture(texture) for texture in textures)


def is_foliage_asset(asset: WorldModel | WorldObject) -> bool:
    store = asset.model_store.casefold()
    return matches_foliage(asset.category, asset.textures, retail=store.startswith("univ:") or ".trk::" in store)


def is_erasable_foliage(world: TrackWorld, obj: WorldObject) -> bool:
    if obj.deleted or obj.frozen or not obj.visible or obj.source == "Retail" or obj.retail_instance_id is not None:
        return False
    return is_foliage_asset(world.models.get(obj.model_key, obj))


def sample_scatter_brush(
    center: tuple[float, float], spacing: tuple[float, ...], *, radius: float, density: int,
    random_yaw: bool, yaw: float, jitter: float, rng: random.Random | None = None,
) -> tuple[list[tuple[int, float, float, float, float]], int]:
    native = native_kit.sample_scatter_brush(
        center, spacing, radius=radius, density=density, random_yaw=random_yaw, yaw=yaw, jitter=jitter, rng=rng,
    )
    if native is not None:
        return native

    gen = rng or random
    next_species = 0
    samples = []
    for _ in range(max(density * 6, 12)):
        if len(samples) >= density:
            break
        angle = gen.uniform(0.0, math.tau)
        distance = radius * math.sqrt(gen.uniform(0.0, 1.0))
        x = center[0] + math.cos(angle) * distance
        z = center[1] + math.sin(angle) * distance
        for offset in range(len(spacing)):
            species = (next_species + offset) % len(spacing)
            if all(math.hypot(x - ox, z - oz) >= max(spacing[species], spacing[other])
                   for other, ox, oz, _, _ in samples):
                sample_yaw = gen.uniform(0.0, 360.0) if random_yaw else yaw
                scale = max(0.35, 1.0 + gen.uniform(-jitter, jitter)) if jitter > 0.0 else 1.0
                samples.append((species, x, z, sample_yaw, scale))
                next_species = (species + 1) % len(spacing)
                break
    return samples, next_species


def swept_scatter_indices(points_xz: np.ndarray, start: np.ndarray, end: np.ndarray, radius: float) -> np.ndarray:
    native = native_kit.swept_scatter_indices(points_xz, start, end, radius)
    if native is not None:
        return native

    direction = end - start
    offsets = points_xz - start
    length_squared = direction @ direction
    if length_squared > 0:
        projection = offsets[:, 0] * direction[0] + offsets[:, 1] * direction[1]
        along = np.clip(projection / length_squared, 0, 1)
        offsets -= along[:, None] * direction
    return np.flatnonzero((offsets * offsets).sum(axis=1) <= radius * radius)
