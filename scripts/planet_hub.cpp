#include "raylib.h"
#include "raymath.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "rlgl.h"
#include "thingies.h"

Model base_planet_model;
std::vector<planet> planets;

void add_planet(double m, double r, double px, double py, double pz, double vx, double vy, double vz, Color c) {
    planet p;
    p.mass = m;
    p.radius = r;
    p.position[0] = px; p.position[1] = py; p.position[2] = pz;
    p.velocity[0] = vx; p.velocity[1] = vy; p.velocity[2] = vz;
    p.color = c;
    planets.push_back(p);
}


void render_planet(const planet& curr_planet) {
	if (curr_planet.trail.size() > 1) {
		rlBegin(RL_LINES);
		for (size_t i = 0; i < curr_planet.trail.size() - 1; i++) {
			float alpha = static_cast<float>(i) / static_cast<float>(curr_planet.trail.size());
			Color c = Fade(curr_planet.color, alpha);
			rlColor4ub(c.r, c.g, c.b, c.a);

			rlVertex3f(
				static_cast<float>(curr_planet.trail[i][0] / scale_range),
				static_cast<float>(curr_planet.trail[i][1] / scale_range),
				static_cast<float>(curr_planet.trail[i][2] / scale_range)
			);
			rlVertex3f(
				static_cast<float>(curr_planet.trail[i + 1][0] / scale_range),
				static_cast<float>(curr_planet.trail[i + 1][1] / scale_range),
				static_cast<float>(curr_planet.trail[i + 1][2] / scale_range)
			);
		}
		rlEnd();
	}

	Vector3 draw_pos = {
		static_cast<float>(curr_planet.position[0] / scale_range),
		static_cast<float>(curr_planet.position[1] / scale_range),
		static_cast<float>(curr_planet.position[2] / scale_range)
	};

	float draw_radius = static_cast<float>(curr_planet.radius / scale_range);

	DrawModel(base_planet_model, draw_pos, draw_radius, curr_planet.color);
}



planet p1, p2, p3, p4;

planet star1, star2, planet1, planet2;

void planet_hub_init() {
	Mesh planet_mesh = GenMeshSphere(1.0f, 32, 32);
	base_planet_model = LoadModelFromMesh(planet_mesh);

	add_planet(2.0e27, 1.1e7, 0.0,     0.0, 0.0, 0.0, 0.0,  -415.0, YELLOW);

	add_planet(1.0e23, 2.2e6, 4.0e7,   0.0, 0.0, 0.0, 0.0, 57768.0, GRAY);

	add_planet(1.5e24, 2.0e6, 8.0e7,   0.0, 0.0, 0.0, 0.0, 40849.0, BLUE);
	add_planet(1.0e20, 6.0e5, 8.25e7,  0.0, 0.0, 0.0, 0.0, 47173.0, LIGHTGRAY);

	add_planet(2.5e25, 5.5e6, 1.6e8,   0.0, 0.0, 0.0, 0.0, 28884.0, ORANGE);
	add_planet(2.0e21, 1.0e6, 1.685e8, 0.0, 0.0, 0.0, 0.0, 42901.0, GOLD);
	add_planet(3.0e21, 1.1e6, 1.725e8, 0.0, 0.0, 0.0, 0.0, 40433.0, BEIGE);

	add_planet(1.2e25, 5.0e6, 2.8e8,   0.0, 0.0, 0.0, 0.0, 21833.0, SKYBLUE);
	add_planet(1.5e21, 1.1e6, 2.90e8,  0.0, 0.0, 0.0, 0.0, 30784.0, WHITE);
	add_planet(1.0e21, 1.0e6, 2.97e8,  0.0, 0.0, 0.0, 0.0, 14974.0, PINK);

	add_planet(1.0e15, 0, 0,  0.0, 0.0, 0.0, 0.0, 50974.0, SKYBLUE);

	log("Planet hub script inited", "INFO");
}



void planet_hub_update() {
	for (size_t i = 0; i < planets.size(); i++) {
		render_planet(planets[i]);
	}
}

void planet_hub_end() {
	UnloadModel(base_planet_model);
	log("Ended planet hub script", "INFO");
}
