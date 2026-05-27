#include "../include/fogo.hpp"
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

int main() {
    iniciarPaleta();

    cout << "\x1b[2J\x1b[?25l";

    int vento = 1;

    while (true) {
        atualizarFisicaFogo(vento);
        renderizarFogo();
        this_thread::sleep_for(chrono::milliseconds(33));

    }
    
    cout << "\x1b[0m\x1b[?25h";
    return 0;
}