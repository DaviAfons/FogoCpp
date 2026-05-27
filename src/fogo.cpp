#include "../include/fogo.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <string>

using namespace std;

const int WIDTH = 80;
const int HEIGHT = 60; 
const int MAX_HEAT = 35;

string bgPaleta[MAX_HEAT + 1];
string fgPaleta[MAX_HEAT + 1];
vector<int> fogo(WIDTH * HEIGHT, 0);

void iniciarPaleta() {
    for (int i = 0; i <= MAX_HEAT; i++) {
        int r = 0, g = 0, b = 0;
        if (i > 0 && i <= 12) { r = (i * 255) / 12; }
        else if (i > 12 && i <= 24) { r = 255; g = ((i - 12) * 255) / 12; }
        else if (i > 24) { r = 255; g = 255; b = ((i - 24) * 255) / 11; }
        
        bgPaleta[i] = "\x1b[48;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
        fgPaleta[i] = "\x1b[38;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
    }
}

void atualizarFisicaFogo(int direcaoVento) {
    // 1. Base oscilante
    for (int i = 0; i < WIDTH; i++) {
        fogo[(HEIGHT - 1) * WIDTH + i] = MAX_HEAT - (rand() % 4);
    }

    // 2. Fagulhas Caóticas (Gera pontos de calor máximo um pouco acima da base)
    if (rand() % 100 < 8) { // 8% de chance a cada frame de soltar uma fagulha
        int fagulhaX = rand() % WIDTH;
        int fagulhaY = (HEIGHT - 1) - (rand() % 5 + 2); // Nasce de 2 a 6 linhas acima da base
        fogo[fagulhaY * WIDTH + fagulhaX] = MAX_HEAT;
    }

    // 3. Propagação com Vento
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 1; y < HEIGHT; y++) {
            int src = y * WIDTH + x;
            
            int desvio = (rand() % 3) - 1 + direcaoVento; 
            int destino = src - WIDTH + desvio;

            if (destino >= 0 && destino < WIDTH * HEIGHT) {
                int decadencia = rand() % 3; 
                int novaTemperatura = fogo[src] - decadencia;
                fogo[destino] = (novaTemperatura > 0) ? novaTemperatura : 0;
            }
        }
    }
}

void renderizarFogo() {
    cout << "\x1b[H"; 
    for (int y = 0; y < HEIGHT - 1; y += 2) { 
        for (int x = 0; x < WIDTH; x++) {
            int topColor = fogo[y * WIDTH + x];         
            int bottomColor = fogo[(y + 1) * WIDTH + x]; 
            cout << bgPaleta[topColor] << fgPaleta[bottomColor] << "▄";
        }
        cout << "\x1b[0m\n"; 
    }
}