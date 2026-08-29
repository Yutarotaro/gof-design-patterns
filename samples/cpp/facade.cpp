#include <string>
#include <iostream>

struct Decoder { std::string decode(const std::string& p) const { return "frames(" + p + ")"; } };
struct Resizer { std::string resize(const std::string& f, int w, int h) const {
    return f + "@" + std::to_string(w) + "x" + std::to_string(h); } };
struct Encoder { std::string encode(const std::string& f, const std::string& c) const {
    return c + "[" + f + "]"; } };

class VideoConverter {                       // ファサード
public:
    std::string toMp4(const std::string& path, int w = 1280, int h = 720) const {
        auto frames = decoder_.decode(path);
        frames      = resizer_.resize(frames, w, h);
        return encoder_.encode(frames, "h264");
    }
private:
    Decoder decoder_; Resizer resizer_; Encoder encoder_;
};

int main() { std::cout << VideoConverter().toMp4("input.mov") << "\n"; }
