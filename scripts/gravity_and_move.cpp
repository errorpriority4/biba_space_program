#include "raylib.h"
#include "raymath.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "rlgl.h"
#include "thingies.h"

// MAIN FUNCTION ==============================================================

void gravity_move_init() {
	log("Gravity and move script inited", "INFO");
}

void gravity_move_update(double dt) {
	for (size_t i = 0; i < planets.size(); i++) {
		for (size_t j = 0; j < planets.size(); j++) {
			if (i == j) continue;

			double dx = planets[j].position[0] - planets[i].position[0];
			double dy = planets[j].position[1] - planets[i].position[1];
			double dz = planets[j].position[2] - planets[i].position[2];

			double dist_sq = dx * dx + dy * dy + dz * dz;
			double dist = std::sqrt(dist_sq);

			if (dist < 1e-5) continue;

			double force = planets[i].get_gravity_force(dist, planets[j].mass);
			double force_dir[3] = { dx / dist, dy / dist, dz / dist };

			planets[i].accelerate(force, force_dir, dt);


		}
	}

		const double max_trail_length = 4.5e8;

	for (size_t i = 0; i < planets.size(); i++) {
		for (int axis = 0; axis < 3; axis++) {
			planets[i].position[axis] += planets[i].velocity[axis] * dt;
		}

		std::array<double, 3> current_pos = {
			planets[i].position[0],
			planets[i].position[1],
			planets[i].position[2]
		};

		if (planets[i].trail.empty()) {
			planets[i].trail.push_back(current_pos);
		} else {
			const auto& last_pos = planets[i].trail.back();
			double dx = current_pos[0] - last_pos[0];
			double dy = current_pos[1] - last_pos[1];
			double dz = current_pos[2] - last_pos[2];
			double dist = std::sqrt(dx * dx + dy * dy + dz * dz);

			if (dist >= 5e5) {
				planets[i].trail.push_back(current_pos);
				planets[i].trail_length += dist;

				while (planets[i].trail.size() > 2 && planets[i].trail_length > max_trail_length) {
					const auto& p0 = planets[i].trail[0];
					const auto& p1 = planets[i].trail[1];
					double seg_dx = p1[0] - p0[0];
					double seg_dy = p1[1] - p0[1];
					double seg_dz = p1[2] - p0[2];

					planets[i].trail_length -= std::sqrt(seg_dx * seg_dx + seg_dy * seg_dy + seg_dz * seg_dz);
					planets[i].trail.pop_front();
				}
			}
		}
	}
}