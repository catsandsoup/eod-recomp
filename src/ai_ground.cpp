#include "ai_ground.h"

#include <algorithm>
#include <cmath>
#include <queue>

namespace ai {

int Ground::cell(Vec p) const {
    const float x = (p.x - left_) / kCell, z = (p.z - down_) / kCell;
    if (!(x >= 1 && z >= 1 && x < kSide - 1 && z < kSide - 1) || state_.empty()) return -1;
    return static_cast<int>(z) * kSide + static_cast<int>(x);
}

void Ground::begin(std::span<const Seed> cars) {
    clear();
    if (cars.empty()) return;
    float x0 = 1e9f, x1 = -1e9f, z0 = 1e9f, z1 = -1e9f;
    for (const Seed &s : cars) x0 = std::min(x0, s.at.x), x1 = std::max(x1, s.at.x), z0 = std::min(z0, s.at.z), z1 = std::max(z1, s.at.z);
    left_ = (x0 + x1) / 2 - kSide * kCell / 2;
    down_ = (z0 + z1) / 2 - kSide * kCell / 2;
    state_.assign(kSide * kSide, 0);
    height_.assign(kSide * kSide, 0);
    for (const Seed &s : cars)
        if (const int c = cell(s.at); c >= 0 && !(state_[static_cast<size_t>(c)] & kOpen)) {
            state_[static_cast<size_t>(c)] |= kOpen;
            height_[static_cast<size_t>(c)] = s.y;
            queue_.push_back(c);
        }
}

bool Ground::survey(const Ask &ask, int probes) {
    if (ready_ || state_.empty()) return ready_;
    const auto passes = [&](int from, int to, float &y) {   // from the middle of one cell to the middle of the next
        const Vec a = middle(from), b = middle(to);
        const int steps = static_cast<int>(kCell / kStep);
        y = height_[static_cast<size_t>(from)];
        for (int i = 0; i <= steps; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(steps);
            const Probe p = ask(a.x + (b.x - a.x) * t, a.z + (b.z - a.z) * t, y);
            --probes;
            // The first one only finds the ground: a car's own height is a little above it.
            if (!p.there || p.up < kUp || std::fabs(p.y - y) > (i ? kClimb : 1.5f)) return false;
            y = p.y;
        }
        return true;
    };
    while (probes > 0 && next_ < queue_.size()) {
        const int c = queue_[next_], x = c % kSide, z = c / kSide;
        for (const auto [dx, dz] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
            const int n = c + dx + dz * kSide;
            if (x + dx < 1 || z + dz < 1 || x + dx >= kSide - 1 || z + dz >= kSide - 1) continue;
            if (state_[static_cast<size_t>(n)] & kAsked) continue;   // tried from the other side
            uint8_t &wall = state_[static_cast<size_t>(dx < 0 || dz < 0 ? n : c)];
            const uint8_t bit = dx ? kNoEast : kNoNorth;
            float y = 0;
            if (!passes(c, n, y)) { wall |= bit; continue; }
            if (!(state_[static_cast<size_t>(n)] & kOpen)) {
                state_[static_cast<size_t>(n)] |= kOpen;
                height_[static_cast<size_t>(n)] = y;
                queue_.push_back(n);
            }
        }
        state_[static_cast<size_t>(c)] |= kAsked;
        ++next_;
    }
    if (next_ < queue_.size()) return false;
    measure();
    return ready_ = true;
}

void Ground::measure() {
    open_count_ = queue_.size();
    std::vector<int>().swap(queue_);
    std::vector<float>().swap(height_);
    // Every cell learns which blocked cell is nearest from its neighbours, down the grid and back up; the distance is to
    // that cell's edge. A thin wall between two open cells counts as if each saw the other one blocked.
    struct Wall { int16_t x = 9999, z = 9999; };
    const auto metres = [](Wall w) {
        const float x = std::max(std::fabs(static_cast<float>(w.x)) - 0.5f, 0.0f), z = std::max(std::fabs(static_cast<float>(w.z)) - 0.5f, 0.0f);
        return std::sqrt(x * x + z * z) * kCell;
    };
    std::vector<Wall> wall(kSide * kSide);
    const auto offer = [&](int c, Wall w) { Wall &old = wall[static_cast<size_t>(c)]; if (metres(w) < metres(old)) old = w; };
    for (int c = 0; c < kSide * kSide; ++c) {
        const uint8_t s = state_[static_cast<size_t>(c)];
        if (!(s & kOpen)) { wall[static_cast<size_t>(c)] = {0, 0}; continue; }
        if (s & kNoEast) offer(c, {1, 0}), offer(c + 1, {-1, 0});
        if (s & kNoNorth) offer(c, {0, 1}), offer(c + kSide, {0, -1});
    }
    const auto learn = [&](int c, int dx, int dz) {
        const Wall w = wall[static_cast<size_t>(c + dx + dz * kSide)];
        if (w.x != 9999) offer(c, {static_cast<int16_t>(w.x + dx), static_cast<int16_t>(w.z + dz)});
    };
    for (int z = 1; z < kSide - 1; ++z) {
        for (int x = 1; x < kSide - 1; ++x) for (int dx : {-1, 0, 1}) learn(z * kSide + x, dx, -1);
        for (int x = 1; x < kSide - 1; ++x) learn(z * kSide + x, -1, 0);
        for (int x = kSide - 2; x > 0; --x) learn(z * kSide + x, 1, 0);
    }
    for (int z = kSide - 2; z > 0; --z) {
        for (int x = 1; x < kSide - 1; ++x) for (int dx : {-1, 0, 1}) learn(z * kSide + x, dx, 1);
        for (int x = 1; x < kSide - 1; ++x) learn(z * kSide + x, -1, 0);
        for (int x = kSide - 2; x > 0; --x) learn(z * kSide + x, 1, 0);
    }
    room_.resize(kSide * kSide);
    for (size_t c = 0; c < room_.size(); ++c) room_[c] = state_[c] & kOpen ? std::max(metres(wall[c]), kCell / 2) : 0;
    // Nobody fits through a thin wall: a little less room on both sides of it than the narrowest car needs.
    for (int c = 0; c < kSide * kSide; ++c) {
        const size_t i = static_cast<size_t>(c);
        if (!(state_[i] & kOpen)) continue;
        if (state_[i] & kNoEast) for (size_t k : {i, i + 1}) room_[k] = std::min(room_[k], 0.9f);
        if (state_[i] & kNoNorth) for (size_t k : {i, i + kSide}) room_[k] = std::min(room_[k], 0.9f);
    }
}

Vec Ground::open_near(Vec p, float room, float within) const {
    Vec best = p;
    float least = within * within;
    if (!ready_ || this->room(p) >= room) return p;
    for (size_t c = 0; c < room_.size(); ++c) {
        if (!(state_[c] & kOpen) || room_[c] < room) continue;
        const Vec at = middle(static_cast<int>(c));
        const float d = (at.x - p.x) * (at.x - p.x) + (at.z - p.z) * (at.z - p.z);
        if (d < least) least = d, best = at;
    }
    return best;
}
float Ground::room(Vec p) const {
    const int c = ready_ ? cell(p) : -1;
    if (c < 0) return 0;
    // Between the middles of the cells, so that driving away from a wall always means more room.
    const float x = (p.x - left_) / kCell - 0.5f, z = (p.z - down_) / kCell - 0.5f, fx = x - std::floor(x), fz = z - std::floor(z);
    const int k = static_cast<int>(z) * kSide + static_cast<int>(x);
    const auto at = [&](int i) { return room_[static_cast<size_t>(i)]; };
    if (at(c) <= 0) return 0;
    return (at(k) * (1 - fx) + at(k + 1) * fx) * (1 - fz) + (at(k + kSide) * (1 - fx) + at(k + kSide + 1) * fx) * fz;
}

float Ground::free_way(Vec from, Vec to, float half_width) const {
    const float dx = to.x - from.x, dz = to.z - from.z, length = std::sqrt(dx * dx + dz * dz);
    if (length < 0.01f) return length;
    // Whoever stands closer to a wall than its own width may still drive away from it.
    float least = std::min(half_width, room(from));
    for (float m = 0; m < length;) {
        const float r = room({from.x + dx / length * m, from.z + dz / length * m});
        if (r <= 0 || r < least - 0.05f) return m;
        least = std::min(half_width, std::max(least, r));
        m += std::max(0.5f, (r - half_width) * 0.7f);
    }
    return room(to) > 0 ? length : std::max(length - kCell, 0.0f);
}
bool Ground::straight(Vec from, Vec to, float half_width) const {
    const float dx = to.x - from.x, dz = to.z - from.z;
    return free_way(from, to, half_width) >= std::sqrt(dx * dx + dz * dz) - 0.01f;
}

Vec Ground::toward(Vec from, Vec to, Vec forward) const {
    const int start = ready_ ? cell(from) : -1, end = ready_ ? cell(to) : -1;
    if (start < 0 || end < 0 || start == end || straight(from, to)) return to;
    struct Mark { uint32_t run = 0; int back = -1; float cost = 0; };
    struct Next { float guess; int cell; bool operator<(const Next &o) const { return guess > o.guess; } };
    static thread_local std::vector<Mark> marks;
    static thread_local uint32_t run = 0;
    marks.resize(kSide * kSide);
    if (!++run) std::fill(marks.begin(), marks.end(), Mark{}), run = 1;
    const int ex = end % kSide, ez = end / kSide;
    const auto guess = [&](int c) {
        const float dx = static_cast<float>(std::abs(c % kSide - ex)), dz = static_cast<float>(std::abs(c / kSide - ez));
        return (std::max(dx, dz) + 0.4142f * std::min(dx, dz)) * kCell;
    };
    std::priority_queue<Next> open;
    marks[static_cast<size_t>(start)] = {run, -1, 0};
    open.push({guess(start), start});
    int nearest = start, looked = 0;
    float nearest_guess = guess(start);
    while (!open.empty() && looked < 20000) {
        const Next n = open.top();
        open.pop();
        const Mark here = marks[static_cast<size_t>(n.cell)];
        const float left = guess(n.cell);
        if (n.guess > here.cost + left * 1.3f + 0.01f && n.cell != start) continue;   // a better way there was found since
        ++looked;
        if (left < nearest_guess) nearest_guess = left, nearest = n.cell;
        if (n.cell == end) break;
        const uint8_t state = state_[static_cast<size_t>(n.cell)];
        for (int k = 0; k < 8; ++k) {
            constexpr int kX[] = {1, -1, 0, 0, 1, 1, -1, -1}, kZ[] = {0, 0, 1, -1, 1, -1, 1, -1};
            const int to_cell = n.cell + kX[k] + kZ[k] * kSide;
            const float r = room_[static_cast<size_t>(to_cell)];
            if (r <= 0) continue;
            if (k < 4) {
                if ((k == 0 && state & kNoEast) || (k == 2 && state & kNoNorth) || (k == 1 && state_[static_cast<size_t>(to_cell)] & kNoEast) ||
                    (k == 3 && state_[static_cast<size_t>(to_cell)] & kNoNorth)) continue;
            } else if (r < 1.5f || room_[static_cast<size_t>(n.cell)] < 1.5f) {
                continue;   // no cutting of corners
            }
            // Turning round first is a detour too.
            const float turn = n.cell == start ? 8 * (1 - (forward.x * static_cast<float>(kX[k]) + forward.z * static_cast<float>(kZ[k])) * (k < 4 ? 1.0f : 0.7071f)) : 0;
            const float cost = here.cost + turn + kCell * (k < 4 ? 1.0f : 1.4142f) * (r < 1.5f ? 25.0f : r < 2.5f ? 5.0f : r < 4 ? 1.7f : 1.0f);
            Mark &m = marks[static_cast<size_t>(to_cell)];
            if (m.run == run && m.cost <= cost) continue;
            m = {run, n.cell, cost};
            open.push({cost + guess(to_cell) * 1.3f, to_cell});
        }
    }
    // Back along the way until a point can be driven to directly: with room for the turn at its end if there is any.
    Vec at = middle(nearest);
    for (const float width : {3.0f, 1.8f, 1.0f})
        for (int c = nearest; c >= 0 && c != start; c = marks[static_cast<size_t>(c)].back) {
            at = middle(c);
            if (std::hypot(at.x - from.x, at.z - from.z) < (width > 1.5f ? 9.0f : 3.0f)) break;
            if (straight(from, at, width)) return at;
        }
    return at;
}

}  // namespace ai
