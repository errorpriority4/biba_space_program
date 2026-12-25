#include "raylib.h"
#include "raymath.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "rlgl.h"
#include "thingies.h"
#include <chrono>
#include <ctime>
#include <cstdio>
#include <fstream>

// JUST FUNCTIONS ======================================================================================

double scale_range = 3e7;

std::string get_time() {
    auto now = std::chrono::system_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ) % 1000;

    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    
    std::tm localTime{};
	#ifdef _WIN32
		localtime_s(&localTime, &now_c);
	#else
		localtime_r(&now_c, &localTime);
	#endif


    char timeBuffer[20];
    std::strftime(timeBuffer, sizeof(timeBuffer), "%Y/%m/%d %H:%M:%S", &localTime);

    char fullBuffer[24];
    std::snprintf(fullBuffer, sizeof(fullBuffer), "%s.%03lld", timeBuffer, static_cast<long long>(ms.count()));

    return std::string(fullBuffer);
}


// FUNCTIONS FOR THINGIES =====================================================================================

Vector3 get_vector_from_direction(double direction[3]) {
	double yawRad = direction[1] * DEG2RAD;
	double pitchRad = direction[2] * DEG2RAD;

  	double cosPitch = std::cos(pitchRad);

   	return Vector3{
        static_cast<float>(cosPitch * std::cos(yawRad)),
        static_cast<float>(std::sin(pitchRad)),
        static_cast<float>(-cosPitch * std::sin(yawRad))
  	};
}

void log(const std::string& log, const std::string& tag) {
    std::ofstream logFile("LOGS.txt", std::ios::app);
    
    if (logFile.is_open()) {
        logFile << get_time() << " [" << tag << "] " << log << "\n";
    }
}


// CAMERA ========================================================================================================

struct camera {

	std::string name = "default";
    int priority = 0;
    bool active = true;

    double position[3] = { 0.0, 0.0, 0.0 };
    double direction[3] = { 0.0, 0.0, 0.0 };
    double up[3] = { 0.0, 1.0, 0.0 };
    float fovy = 45.0f;
	int projection = 0;

	Camera3D to_raylib() {

		Camera3D cam = { 0 };

		cam.position = { (float)position[0], (float)position[1], (float)position[2] };
		cam.up = { (float)up[0], (float)up[1], (float)up[2] };
		cam.fovy = fovy;
		cam.projection = projection;
		
		Vector3 dir_vector = get_vector_from_direction(direction);

		cam.target = {
			cam.position.x + dir_vector.x,
			cam.position.y + dir_vector.y,
			cam.position.z + dir_vector.z
		};

		return cam;

	}

	std::vector<std::string> get_debug_info() {
        return {
            "Name: " + name,
            "Priority: " + std::to_string(priority),
            "Active: " + std::string(active ? "true" : "false"),
            "Pos: " + std::to_string(position[0]) + ", " + std::to_string(position[1]) + ", " + std::to_string(position[2]),
			"Direction: " + std::to_string(direction[0])  + ", " +  std::to_string(direction[1])  + ", " +  std::to_string(direction[2]),
			"Up: " + std::to_string(up[0])  + ", " +  std::to_string(up[1])  + ", " +  std::to_string(up[2]),
			"FOV: " + std::to_string(fovy),
			"Projection: " + std::to_string(projection)
        };
    }
};

// MAIN =====================================================================================================================================

int main() {
	ChangeDirectory("..");

	std::string version = " Beta 0.1.0";

	int screenWidth = 1920;
	int screenHeight = 1080;

	const std::string heading = "Biba Space Program v" + version;

	log(heading + " STARTING\n", "INFO");

	SetConfigFlags(FLAG_FULLSCREEN_MODE);

	InitWindow(screenWidth, screenHeight, heading.c_str());

	SetTargetFPS(920);

	log("Window inited", "INFO");

	Image icon = LoadImage("textures/BIBA_LOGO.png");

	ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

	if (IsImageValid(icon)) {

        SetWindowIcon(icon);
        log("Icon finded", "INFO");
		
		UnloadImage(icon);
    }

	else {
        log("Icon is not finded", "WARN");
	}

	camera camera_test;
	camera_test.name = "camera_test";
	camera_test.priority = 1;
	camera_test.fovy = 90;
	camera_test.position[1] = 1;

	log("Camera inited", "INFO");

	Mesh sphere = GenMeshSphere(1.0f, 32, 32);
	Model skybox = LoadModelFromMesh(sphere);

	Image spaceImg = LoadImage("textures/space.png");
	ImageFlipHorizontal(&spaceImg);
	Texture2D spaceTex = LoadTextureFromImage(spaceImg);
	UnloadImage(spaceImg);

	skybox.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = spaceTex;

	Color default_camera_bg = { 5, 5, 15, 255 };
	Color debug_fps = { 0, 255, 0, 255 };
	Color debug_camera = { 0, 155, 0, 255 };

	log("Skybox inited", "INFO");

	float moveSpeed = 3;

	bool exitGame = false;

	log("Initing other scripts", "INFO");

	planet_mesh_init();
	audio_init();
	planet_hub_init();
	gravity_move_init();

	log("Other scripts inited", "INFO");

	double timewarp = 100;

	while (!WindowShouldClose() && !exitGame) {
		float dt = GetFrameTime();

		audio_update();
		gravity_move_update(dt * timewarp);

		if (IsKeyPressed(KEY_ESCAPE)) {
        	exitGame = true;
    	}

		if (IsKeyDown(KEY_RIGHT)) camera_test.direction[1] -= camera_test.fovy * dt;
        if (IsKeyDown(KEY_LEFT)) camera_test.direction[1] += camera_test.fovy * dt;
		if (IsKeyDown(KEY_UP)) camera_test.direction[2] += camera_test.fovy * dt;
		if (IsKeyDown(KEY_DOWN)) camera_test.direction[2] -= camera_test.fovy * dt;
		if (IsKeyDown(KEY_ONE)) timewarp /= (1 + dt * 2);
		if (IsKeyDown(KEY_TWO)) timewarp *= (1 + dt * 2);
		if (IsKeyDown(KEY_THREE)) timewarp = 100;

		scale_range -= GetMouseWheelMove() * scale_range / 10;

		if (camera_test.direction[2] > 89.0)  camera_test.direction[2] = 89.0;
        if (camera_test.direction[2] < -89.0) camera_test.direction[2] = -89.0;

		Vector3 forward = get_vector_from_direction(camera_test.direction);
		Vector3 worldUp = { (float)camera_test.up[0], (float)camera_test.up[1], (float)camera_test.up[2] };
		Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, worldUp));
		Vector3 up = Vector3CrossProduct(right, forward);


        if (IsKeyDown(KEY_W)) {
            camera_test.position[0] += forward.x * moveSpeed * dt;
            camera_test.position[1] += forward.y * moveSpeed * dt;
            camera_test.position[2] += forward.z * moveSpeed * dt;
        }
        if (IsKeyDown(KEY_S)) {
            camera_test.position[0] -= forward.x * moveSpeed * dt;
            camera_test.position[1] -= forward.y * moveSpeed * dt;
            camera_test.position[2] -= forward.z * moveSpeed * dt;
        }
        if (IsKeyDown(KEY_A)) {
            camera_test.position[0] -= right.x * moveSpeed * dt;
            camera_test.position[1] -= right.y * moveSpeed * dt;
            camera_test.position[2] -= right.z * moveSpeed * dt;
        }
        if (IsKeyDown(KEY_D)) {
            camera_test.position[0] += right.x * moveSpeed * dt;
            camera_test.position[1] += right.y * moveSpeed * dt;
            camera_test.position[2] += right.z * moveSpeed * dt;
        }
		if (IsKeyDown(KEY_LEFT_SHIFT)) {
            camera_test.position[0] += up.x * moveSpeed * dt;
            camera_test.position[1] += up.y * moveSpeed * dt;
            camera_test.position[2] += up.z * moveSpeed * dt;
        }
		if (IsKeyDown(KEY_LEFT_CONTROL)) {
            camera_test.position[0] -= up.x * moveSpeed * dt;
            camera_test.position[1] -= up.y * moveSpeed * dt;
            camera_test.position[2] -= up.z * moveSpeed * dt;
        }


        BeginDrawing();

		int fps = GetFPS();

        ClearBackground(default_camera_bg);

		BeginMode3D(camera_test.to_raylib());
			rlDisableBackfaceCulling();
			rlDisableDepthMask();
				DrawModel(skybox, camera_test.to_raylib().position, 1.0f, WHITE);
			rlEnableBackfaceCulling();
			rlEnableDepthMask();

            DrawGrid(20, 1.0f);

			planet_hub_update();
        EndMode3D();

		DrawText(TextFormat("%d", fps), 10, 40, 20, debug_fps);
		DrawText(TextFormat("%.2f", timewarp), 10, 400, 20, debug_fps);

		auto info = camera_test.get_debug_info();
		for (int i = 0; i < info.size(); i++) {
   			DrawText(info[i].c_str(), 10, 70 + i * 25, 20, debug_camera);
		}

        EndDrawing();
    }

	log("Ending other scripts", "INFO");

	audio_close();
	planet_mesh_end();
	planet_hub_end();
	UnloadTexture(spaceTex);
	UnloadModel(skybox);

	log("Ended other scripts", "INFO");
	log("Closing window\n", "INFO");

	CloseWindow();
    return 0;
}