#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <thread>

#include "dynarray.hpp"
#include "vec3.hpp"

struct Particle {
    Vec3 pos;
    Vec3 vel;
    int life;
};

class World {
public:
    World(double width, double height, unsigned seed)
        : width_(width),
          height_(height),
          rng_(seed),
          attractor_(width / 2.0, height / 3.0, 0.0) {}

    void spawn(int count) {
        std::uniform_real_distribution<double> px(0.0, width_);
        std::uniform_real_distribution<double> py(height_ * 0.8, height_);
        std::uniform_real_distribution<double> speed(-3.0, 3.0);
        std::uniform_int_distribution<int> life(60, 180);

        for (int i = 0; i < count; ++i) {
            Particle p;
            p.pos = Vec3(px(rng_), py(rng_), 0.0);
            p.vel = Vec3(speed(rng_), speed(rng_) * 0.5, 0.0);
            p.life = life(rng_);
            particles_.push_back(p);
        }
    }

    void step(double dt) {
        const Vec3 gravity(0.0, -9.8, 0.0);

        for (size_t i = 0; i < particles_.size(); ++i) {
            Particle& p = particles_[i];

            Vec3 toward = attractor_ - p.pos;
            double dist2 = toward.length_squared() + 1.0;

            p.vel += gravity * dt;
            p.vel += toward.normalized() * (pull_ / dist2) * dt;
            p.pos += p.vel * dt;

            if (p.pos.y < 0.0) {
                p.pos.y = 0.0;
                p.vel.y = -p.vel.y * 0.6;
            }
            if (p.pos.x < 0.0 || p.pos.x > width_) {
                p.vel.x = -p.vel.x * 0.8;
                p.pos.x = std::min(std::max(p.pos.x, 0.0), width_);
            }
            --p.life;
        }

        // walk backwards so erase() does not skip anything
        for (size_t i = particles_.size(); i-- > 0;) {
            if (particles_[i].life <= 0) particles_.erase(i);
        }
    }

    size_t count() const { return particles_.size(); }

    void render(std::ostream& out) const {
        const int cols = 60;
        const int rows = 20;
        DynArray<std::string> canvas(rows, std::string(cols, ' '));

        for (const Particle& p : particles_) {
            int col = static_cast<int>(p.pos.x / width_ * (cols - 1));
            int row = rows - 1 - static_cast<int>(p.pos.y / height_ * (rows - 1));
            if (col < 0 || col >= cols || row < 0 || row >= rows) continue;
            canvas[row][col] = p.life > 30 ? '*' : '.';
        }

        int ax = static_cast<int>(attractor_.x / width_ * (cols - 1));
        int ay = rows - 1 - static_cast<int>(attractor_.y / height_ * (rows - 1));
        canvas[ay][ax] = 'O';

        for (size_t r = 0; r < canvas.size(); ++r) {
            out << '|' << canvas[r] << "|\n";
        }
        out << "particles alive: " << particles_.size() << '\n';
    }

private:
    double width_;
    double height_;
    std::mt19937 rng_;
    Vec3 attractor_;
    double pull_ = 40.0;
    DynArray<Particle> particles_;
};

int main(int argc, char** argv) {
    int frames = argc > 1 ? std::atoi(argv[1]) : 300;
    unsigned seed = argc > 2 ? static_cast<unsigned>(std::atoi(argv[2])) : 42u;
    const double dt = 0.05;

    World world(60.0, 20.0, seed);
    size_t total_spawned = 0;

    for (int f = 0; f < frames; ++f) {
        if (f % 10 == 0) {
            world.spawn(8);
            total_spawned += 8;
        }
        world.step(dt);

        std::cout << "\033[2J\033[H";
        std::cout << "frame " << (f + 1) << "/" << frames << '\n';
        world.render(std::cout);
        std::cout.flush();

        std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }

    std::cout << "spawned " << total_spawned
              << ", still alive " << world.count() << '\n';
    return 0;
}
