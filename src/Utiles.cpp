#include "Utiles.h"

#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
#endif

namespace utiles {

    void prepararConsola() {
#ifdef _WIN32
        // Hace que la consola de Windows interprete el codigo fuente como UTF-8,
        // asi los acentos y los simbolos se ven bien.
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
#endif
    }

    void iniciarAzar() {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }

    int azar(int desde, int hasta) {
        if (hasta < desde) {
            int aux = desde;
            desde = hasta;
            hasta = aux;
        }
        return desde + std::rand() % (hasta - desde + 1);
    }

    void limpiarPantalla() {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    void pausa() {
        std::cout << "\n  Presione ENTER para continuar...";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int leerEntero(const std::string& mensaje, int minimo, int maximo) {
        int valor = 0;
        while (true) {
            std::cout << mensaje;
            if (std::cin >> valor) {
                // Descarto lo que quedo en el buffer despues del numero.
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                if (valor >= minimo && valor <= maximo) {
                    return valor;
                }
                std::cout << "  >> Ingrese un valor entre " << minimo
                          << " y " << maximo << ".\n";
            } else {
                // Si se acabo la entrada (Ctrl+Z / Ctrl+D) no tiene sentido
                // seguir preguntando: cortaria en un bucle infinito.
                // Devuelvo el maximo porque en todos los menus del juego
                // la ultima opcion es "salir" / "abandonar" / "huir".
                if (std::cin.eof()) {
                    std::cout << "\n  Entrada terminada.\n";
                    return maximo;
                }
                // El usuario escribio algo que no es un numero: limpio el estado de cin.
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "  >> Eso no es un numero valido.\n";
            }
        }
    }

    std::string leerTexto(const std::string& mensaje) {
        std::string texto;
        while (true) {
            std::cout << mensaje;
            std::getline(std::cin, texto);
            if (!texto.empty()) {
                return texto;
            }
            if (std::cin.eof()) {
                return "Anonimo";
            }
            std::cout << "  >> No puede quedar vacio.\n";
        }
    }

    void barra(const std::string& etiqueta, int actual, int maximo, int ancho) {
        if (maximo <= 0) maximo = 1;
        if (actual < 0) actual = 0;
        if (actual > maximo) actual = maximo;

        int llenos = (actual * ancho) / maximo;

        std::cout << etiqueta << " [";
        for (int i = 0; i < ancho; ++i) {
            std::cout << (i < llenos ? '#' : '.');
        }
        std::cout << "] " << actual << "/" << maximo << "\n";
    }

    void linea(char caracter, int ancho) {
        for (int i = 0; i < ancho; ++i) {
            std::cout << caracter;
        }
        std::cout << "\n";
    }

    void titulo(const std::string& texto) {
        linea('=');
        std::cout << "  " << texto << "\n";
        linea('=');
    }
}
