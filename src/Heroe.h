#ifndef HEROE_H
#define HEROE_H

#include "Personaje.h"
#include "Inventario.h"

// ------------------------------------------------------------------
// HERENCIA + COMPOSICION
// ------------------------------------------------------------------
// Heroe ES UN Personaje            -> herencia  (class Heroe : public Personaje)
// Heroe TIENE UN Inventario        -> composicion (el Inventario es un atributo)
//
// La diferencia importa: el heroe no "es" una mochila, la tiene. Cuando el
// Heroe se destruye, su Inventario se destruye con el.
// ------------------------------------------------------------------
class Heroe : public Personaje {
private:
    int nivel_;
    int experiencia_;
    int oro_;
    int pisoMasProfundo_;
    Inventario mochila_;   // <-- composicion

    int experienciaNecesaria() const;

public:
    Heroe(const std::string& nombre);

    int nivel() const;
    int experiencia() const;
    int oro() const;
    int pisoMasProfundo() const;

    // Acceso controlado a la mochila: se puede mirar y usar, no reemplazar.
    const Inventario& mochila() const;

    void ganarExperiencia(int cantidad);
    void ganarOro(int cantidad);
    void gastarOro(int cantidad);
    void registrarPiso(int piso);

    bool guardarItem(const Item& item);
    bool usarItem(int indice);

    // Suma los bonus de las armas/armaduras ya equipadas.
    void equipar(const Item& item);

    // Sobrescriben (override) los metodos virtuales puros de Personaje.
    int calcularAtaque() const override;
    std::string ficha() const override;

    void mostrarEstado() const;

    // Usados al cargar una partida desde archivo.
    void restaurarDesdeArchivo(int nivel, int experiencia, int oro, int vida,
                               int vidaMaxima, int ataque, int defensa, int piso);
    void agregarItemCrudo(const Item& item);
    void limpiarMochila();
};

#endif // HEROE_H
