// ------------------------------------------------------------------
// La Mazmorra de los Siete Pisos
// Mini RPG por turnos en consola - C++
//
// Proyecto de practica: repasa memoria dinamica, clases, encapsulamiento,
// composicion, herencia, enumeradores y archivos.
// ------------------------------------------------------------------

#include "Juego.h"
#include "Utiles.h"

int main() {
    utiles::prepararConsola();
    utiles::iniciarAzar();

    Juego juego;
    juego.ejecutar();

    return 0;
}
