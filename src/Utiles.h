#ifndef UTILES_H
#define UTILES_H

#include <string>

// Funciones auxiliares que no pertenecen a ninguna clase.
// Van dentro de un namespace para no contaminar el espacio global.
namespace utiles {

    // Configura la consola para que muestre bien los acentos (solo hace algo en Windows).
    void prepararConsola();

    // Inicializa el generador de numeros aleatorios. Llamar una sola vez al arrancar.
    void iniciarAzar();

    // Devuelve un entero aleatorio entre 'desde' y 'hasta', ambos incluidos.
    int azar(int desde, int hasta);

    // Limpia la pantalla de la consola.
    void limpiarPantalla();

    // Muestra "Presione ENTER para continuar..." y espera.
    void pausa();

    // Pide un entero por teclado hasta que el usuario ingrese uno valido en el rango.
    int leerEntero(const std::string& mensaje, int minimo, int maximo);

    // Pide una linea de texto no vacia.
    std::string leerTexto(const std::string& mensaje);

    // Dibuja una barra de progreso tipo [#####-----] 50/100
    void barra(const std::string& etiqueta, int actual, int maximo, int ancho = 20);

    // Dibuja una linea separadora.
    void linea(char caracter = '-', int ancho = 50);

    // Titulo centrado entre lineas.
    void titulo(const std::string& texto);
}

#endif // UTILES_H
