import os
from pathlib import Path
import struct
import tempfile
import unittest

from PySide6.QtTest import QTest
from PySide6.QtWidgets import QApplication, QWidget

from native_preview import create_playtest_surface


@unittest.skipUnless(os.name == "posix", "requires the local frame stream")
class NativePlaytestSurfaceTests(unittest.TestCase):
    def test_frames_are_painted_after_publication_and_invalid_frames_are_ignored(self):
        import fcntl

        app = QApplication.instance() or QApplication([])
        with tempfile.TemporaryDirectory() as folder:
            stream_path = Path(folder) / "frames"
            parent = QWidget()
            parent.resize(200, 100)
            surface = create_playtest_surface(parent, stream_path)
            if surface is None:
                self.skipTest("build the native editor playtest widget")
            surface.resize(parent.size())
            parent.show()
            self.addCleanup(parent.close)
            app.processEvents()
            self.assertEqual(surface.property("frameSequence"), 0)

            with stream_path.open("w+b") as stream:
                stream.truncate(32 + 1280 * 720 * 4)

                def publish(sequence, color, stride=8):
                    stream.seek(0)
                    stream.write(struct.pack("<4sIIIIIQ", b"EODF", 1, 32, 2, 1, stride, sequence))
                    stream.write(bytes((*color, 255)) * 2)
                    stream.flush()

                def wait_for_sequence(sequence):
                    for _ in range(50):
                        if surface.property("frameSequence") == sequence:
                            break
                        QTest.qWait(10)
                    self.assertEqual(surface.property("frameSequence"), sequence)

                fcntl.flock(stream, fcntl.LOCK_EX | fcntl.LOCK_NB)
                publish(1, (21, 125, 215))
                QTest.qWait(50)
                self.assertEqual(surface.property("frameSequence"), 0)
                fcntl.flock(stream, fcntl.LOCK_UN)

                wait_for_sequence(1)
                center = surface.rect().center()
                self.assertEqual(surface.grab().toImage().pixelColor(center).getRgb(), (21, 125, 215, 255))

                fcntl.flock(stream, fcntl.LOCK_EX)
                publish(2, (87, 43, 17), stride=4)
                fcntl.flock(stream, fcntl.LOCK_UN)
                QTest.qWait(50)
                self.assertEqual(surface.property("frameSequence"), 1)
                self.assertEqual(surface.grab().toImage().pixelColor(center).getRgb(), (21, 125, 215, 255))

                fcntl.flock(stream, fcntl.LOCK_EX)
                publish(3, (87, 43, 17))
                fcntl.flock(stream, fcntl.LOCK_UN)
                wait_for_sequence(3)
                self.assertEqual(surface.grab().toImage().pixelColor(center).getRgb(), (87, 43, 17, 255))
