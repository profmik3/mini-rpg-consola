#ifndef JUEGO_H
#define JUEGO_H

#include "Heroe.h"
#include "Enemigo.h"
#include "Item.h"

#include <string>

// Enumerador para las acciones del combate.
enum class Accion {
    Atacar = 1,
    Defender,
    UsarItem,
    Huir
};

// Enumerador para los eventos que aparecen al explorar.
enum class Evento {
    Combate,
    Tesoro,
    Descanso
};

// ------------------------------------------------------------------
// Clase que orquesta todo el juego.
// Guarda los "moldes" de enemigos e items leidos desde archivo en
// arreglos dinamicos, y el heroe actual en un puntero.
// ------------------------------------------------------------------
class Juego {
private:
    Heroe* heroe_;                  // memoria dinamica: new en nuevaPartida, delete en el destructor

    Enemigo* plantillasEnemigos_;   // arreglo dinamico leido de data/enemigos.txt
    int cantidadEnemigos_;

    Item* catalogoItems_;           // arreglo dinamico leido de data/items.txt
    int cantidadItems_;

    int piso_;
    bool enJuego_;

    // --- archivos ---
    static std::string rutaDeDatos(const std::string& archivo);
    bool cargarEnemigos();
    bool cargarItems();
    void guardarPartida() const;
    bool cargarPartida();
    void registrarEnRanking() const;
    void mostrarRanking() const;

    // --- flujo ---
    void menuPrincipal();
    void nuevaPartida();
    void bucleMazmorra();
    Evento sortearEvento() const;
    void combate();
    void tesoro();
    void descanso();
    void abrirMochila();
    void muerte();

    // Prohibo copiar el Juego: tiene punteros propios y no necesita copiarse.
    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;

public:
    Juego();
    ~Juego();

    void ejecutar();
};

#endif // JUEGO_H
