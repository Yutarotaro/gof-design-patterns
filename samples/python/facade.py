class Decoder:
    def decode(self, path): return f"frames({path})"

class Resizer:
    def resize(self, frames, w, h): return f"{frames}@{w}x{h}"

class Encoder:
    def encode(self, frames, codec): return f"{codec}[{frames}]"

class VideoConverter:                       # ファサード
    def __init__(self):
        self._decoder = Decoder()
        self._resizer = Resizer()
        self._encoder = Encoder()

    def to_mp4(self, path, width=1280, height=720) -> str:
        frames = self._decoder.decode(path)
        frames = self._resizer.resize(frames, width, height)
        return self._encoder.encode(frames, "h264")

print(VideoConverter().to_mp4("input.mov"))
# 細かい制御が要る人は Decoder / Resizer / Encoder を直接使えばよい
