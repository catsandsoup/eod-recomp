// track_film.h - the game's own fly-by film of each track (DATA/VIDEO/<TRACK>.M2V), playing in the menu.
// Decoded and enlarged on a background thread; nothing runs while nobody asks for a picture.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace track_film {

// One MPEG-2 video stream, a picture at a time in the order they are shown.
class Decoder {
  public:
    Decoder() = default;
    Decoder(const Decoder &) = delete;  // it points into itself
    bool open(const std::string &path);
    bool still(std::vector<uint8_t> film);  // the first whole picture of a piece of a film
    bool next();     // false at the end of the film
    void rewind();   // to the first shot after the title card
    int width() const { return w_; }
    int height() const { return h_; }
    const uint8_t *luma() const { return shown_->y.data(); }        // width() x height(), 16..235
    const uint8_t *cb() const { return shown_->c[0].data(); }       // half the size both ways
    const uint8_t *cr() const { return shown_->c[1].data(); }

  private:
    struct Picture { std::vector<uint8_t> y, c[2]; };
    struct Bits;
    bool more(size_t upto);
    bool unit(size_t &start, size_t &end);  // the next start code and where its data stops
    void sequence(Bits b);
    void extension(Bits b);
    void slice(int row, Bits b);
    void block(Bits &b, int plane, bool intra, int16_t *out);
    void vectors(Bits &b, int back);
    void predict(int mbx, int mby, bool forward, bool backward);
    void compensate(const Picture &ref, int mbx, int mby, int parts, int part, const int *mv, int field, bool blend);

    std::string path_;
    std::vector<uint8_t> data_;
    size_t at_ = 0, first_ = 0;
    bool all_ = false;
    int w_ = 0, h_ = 0, mw_ = 0, mh_ = 0, refs_ = 0;
    uint8_t intra_q_[64], inter_q_[64];
    int type_ = 0, f_code_[2][2] = {{1, 1}, {1, 1}}, dc_bits_ = 0;
    bool frame_only_ = true, concealment_ = false, odd_q_ = false, b15_ = false, alternate_ = false, broken_ = false;
    int scale_ = 1, dc_[3] = {}, pmv_[2][2][2] = {}, mv_[2][2][2] = {}, select_[2][2] = {};
    int motion_ = 2;  // 1 = two fields, 2 = the whole frame
    Picture pic_[4];
    Picture *older_ = &pic_[0], *newer_ = &pic_[1], *between_ = &pic_[2], *now_ = &pic_[0], *shown_ = &pic_[0];
    bool pending_ = false;
};

void set_folder(const std::string &video_folder);
bool has(const std::string &track);
// The film's picture now, or 0 until the first one is ready. Call it every frame the film is on screen;
// `aspect` is the shape it fills (the edges are cropped to fit).
uint32_t play(const std::string &track, float aspect);

// One picture of an event film, RGBA, its pixels 10:11: "BUS@27901966" is the key frame whose packet starts at that byte
// of DATA/VIDEO/BUS.PSS. False without the film. Any thread.
bool still(const std::string &spot, std::vector<uint8_t> &rgba, int &w, int &h);
}
