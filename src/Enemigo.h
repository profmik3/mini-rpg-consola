#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "Personaje.h"

// Otra clase hija de Personaje. Igual que Heroe, ES UN Personaje,
// pero implementa calcularAtaque() y ficha() a su manera.
class Enemigo : public Personaje {
private:
    int experienciaQueDa_;
    int oroQueDa_;

public:
    Enemigo();
    Enemigo(const std::string& nombre, int vida, int ataque, int defensa,
            int experienciaQueDa, int oroQueDa);

    int experienciaQueDa() const;
    int oroQueDa() const;

    // Devuelve una copia escalada segun el piso de la mazmorra:
    // mas abajo, enemigos mas fuertes.
    Enemigo escalado(int piso) const;

    int calcularAtaque() const override;
    std::string ficha() const override;
};

#endif // ENEMIGO_H
