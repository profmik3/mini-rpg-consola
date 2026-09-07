#include "Enemigo.h"
#include "Utiles.h"

Enemigo::Enemigo()
    : Personaje("Sombra", 10, 3, 0),
      experienciaQueDa_(1),
      oroQueDa_(1) {
}

Enemigo::Enemigo(const std::string& nombre, int vida, int ataque, int defensa,
                 int experienciaQueDa, int oroQueDa)
    : Personaje(nombre, vida, ataque, defensa),
      experienciaQueDa_(experienciaQueDa),
      oroQueDa_(oroQueDa) {
}

int Enemigo::experienciaQueDa() const { return experienciaQueDa_; }
int Enemigo::oroQueDa() const         { return oroQueDa_; }

Enemigo Enemigo::escalado(int piso) const {
    if (piso < 1) {
        piso = 1;
    }
    // Cada piso suma un 15% aproximado a las estadisticas base.
    int extra = piso - 1;
    int vida     = vidaMaxima_ + (vidaMaxima_ * extra * 15) / 100;
    int ataque   = ataque_     + (ataque_ * extra * 15) / 100;
    int defensa  = defensa_    + extra / 2;
    int exp      = experienciaQueDa_ + extra * 2;
    int oro      = oroQueDa_ + extra * 2;

    return Enemigo(nombre_, vida, ataque, defensa, exp, oro);
}

int Enemigo::calcularAtaque() const {
    int minimo = (ataque_ * 7) / 10;
    int maximo = (ataque_ * 11) / 10;
    if (minimo < 1) minimo = 1;
    if (maximo < minimo) maximo = minimo;
    return utiles::azar(minimo, maximo);
}

std::string Enemigo::ficha() const {
    return nombre_ + " [" + std::to_string(vida_) + "/" +
           std::to_string(vidaMaxima_) + " vida]";
}
