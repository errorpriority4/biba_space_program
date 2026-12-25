#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include "thingies.h"

// STRUCTS ===========================================================================================

struct game_texture { 
	Texture2D texture;

	std::string path;
	std::string name;
 };

// TEXTURE TO ASCII =============================================================================================

std::string TextureToAscii(game_texture game_texture, int targetWidth = 80) {
    if (game_texture.texture.id == 0 || game_texture.texture.width == 0 || game_texture.texture.height == 0) {
        return "TEXTURE TO ASCII ERROR: NO TEXTURE " + game_texture.path + game_texture.name + "\n";
    }

    Image img = LoadImageFromTexture(game_texture.texture);
    
    float aspect = (float)img.height / (float)img.width;
    int targetHeight = (int)(targetWidth * aspect * 0.5f);
    if (targetHeight < 1) targetHeight = 1;
    ImageResize(&img, targetWidth, targetHeight);
    
    Color* pixels = LoadImageColors(img);
    int totalPixels = img.width * img.height;

    float minVal = 255.0f;
    float maxVal = 0.0f;
    std::vector<float> values(totalPixels);

    for (int i = 0; i < totalPixels; i++) {
        float alpha = pixels[i].a / 255.0f;
        float val = std::max({ (float)pixels[i].r, (float)pixels[i].g, (float)pixels[i].b }) * alpha;
        
        values[i] = val;
        if (val < minVal) minVal = val;
        if (val > maxVal) maxVal = val;
    }

    const std::string chars = " .:-=+*#%@";
    std::string asciiArt;
    float range = maxVal - minVal;

    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            float val = values[y * img.width + x];
            float normalized = (range > 0.0f) ? (val - minVal) / range : 0.0f;
            int index = (int)(normalized * (chars.length() - 1));
            asciiArt += chars[index];
        }
        asciiArt += '\n';
    }

    UnloadImageColors(pixels);
    UnloadImage(img);
    return asciiArt;
}

// MESH :( ===================================================================================================



// START & UPDATE & END ===================================================================

game_texture debug_texture;

void planet_mesh_init() {
	debug_texture = { LoadTexture("textures/YA.png"), "textures/", "YA.png" };

	std::cout << "DEBUG TEXTURE: \n" << TextureToAscii(debug_texture) + "\n";

	log("Planet mesh script inited", "INFO");
}

void planet_mesh_end() {
	UnloadTexture(debug_texture.texture);

	log("Ended planet mesh script", "INFO");
}