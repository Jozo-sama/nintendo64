#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

// Convertit un pixel RGBA32 (8-bit par canal) en RGBA16 natif N64 (5-5-5-1)
// R: 5 bits, G: 5 bits, B: 5 bits, A: 1 bit (0 ou 1)
unsigned short rgba32_to_rgba16(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r >> 3) << 11) | ((g >> 3) << 6) | ((b >> 3) << 1) | (a >> 7);
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <fichier_image.png>\n";
        return 1;
    }

    int width, height, channels;
    // On force le chargement en 4 canaux (RGBA) pour éviter les surprises
    unsigned char *pixels = stbi_load(argv[1], &width, &height, &channels, 4); 
    
    if (!pixels) {
        std::cout << "Erreur : Impossible d'ouvrir ou de lire le fichier image.\n";
        return 1;
    }

    // Alerte TMEM N64 : 4 Ko max pour une texture RGBA16 (soit 2048 pixels au total)
    int total_pixels = width * height;
    if (total_pixels > 2048) {
        std::cout << "Attention : Cette image contient " << total_pixels << " pixels.\n"
                  << "En RGBA16, elle fera " << (total_pixels * 2) << " octets.\n"
                  << "La TMEM de la N64 est limitee a 4096 octets (2048 pixels).\n"
                  << "L'image risque de ne pas s'afficher correctement sans decoupage.\n\n";
    }

    std::ofstream file("brick.h");
    if (!file) {
        std::cout << "Erreur lors de la creation du fichier grass.h\n";
        stbi_image_free(pixels);
        return 1;
    }

    // Génération du header C
    file << "/* Genere automatiquement - Taille : " << width << "x" << height << " */\n";
    file << "unsigned short grass[] = {\n\t\t";

    for (int i = 0; i < total_pixels; i++) {
        int idx = i * 4; // 4 octets par pixel en entrée (RGBA)
        
        unsigned short texel = rgba32_to_rgba16(pixels[idx], pixels[idx+1], pixels[idx+2], pixels[idx+3]);
        
        // Écriture au format hexadécimal (ex: 0x1fbf)
        file << "0x" << std::hex << std::setw(4) << std::setfill('0') << texel;

        // Ajoute une virgule pour tous les éléments sauf le tout dernier
        if (i < total_pixels - 1) {
            file << ", ";
        }

        // Retour à la ligne à chaque fin de ligne de l'image pour la lisibilité
        if ((i + 1) % width == 0 && i < total_pixels - 1) {
            file << "\n\t\t";
        }
    }

    file << "\n};\n";

    // Libération propre des ressources
    file.close();
    stbi_image_free(pixels);

    std::cout << "Conversion terminee avec succes ! Fichier 'grass.h' genere.\n";
    return 0;
}