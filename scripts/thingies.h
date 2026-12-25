#pragma once

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <array>
#include <deque>

struct planet {
	double G = 6.67430e-11;

	double position[3] = { 0, 0, 0 };
	double velocity[3] = { 0, 0, 0 };

	double mass = 1;
	double radius = 1;

	double get_gravity_force(double distance, double second_mass) const {
		return G * ((mass * second_mass) / (distance * distance));
	}

	void accelerate(double force, const double force_direction[3], double dt) {
		for (int i = 0; i < 3; i++) {
			velocity[i] += (force_direction[i] * force / mass) * dt;
		}
	}

	Color color = { 255, 255, 255, 255 };

	std::deque<std::array<double, 3>> trail;
	double trail_length = 0.0;
};

struct sun {
	double G = 6.67430e-11;

	double position[3] = { 0, 0, 0 };
	double velocity[3] = { 0, 0, 0 };

	double mass = 1;
	double radius = 1;

	double get_gravity_force(double distance, double second_mass) const {
		return G * ((mass * second_mass) / (distance * distance));
	}

	void accelerate(double force, const double force_direction[3], double dt) {
		for (int i = 0; i < 3; i++) {
			velocity[i] += (force_direction[i] * force / mass) * dt;
		}
	}

	Color color = { 255, 255, 224, 255 };

	std::string halo = "/textures/default_halo";
	double halo_radius_pixels_for_radius = 512;
};

Vector3 get_vector_from_direction(double direction[3]);

void planet_mesh_init();
void planet_mesh_end();

void audio_init();
void audio_update();
void audio_close();

void planet_hub_init();
void planet_hub_update();
void planet_hub_end();

void gravity_move_init();
void gravity_move_update(double dt);

void log(const std::string& log, const std::string& tag);

extern double scale_range;
extern std::vector<planet> planets;
