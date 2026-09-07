#include "Personaje.h"

Personaje::Personaje(const std::string& nombre, int vidaMaxima, int ataque, int defensa)
    : nombre_(nombre),
      vidaMaxima_(vidaMaxima > 0 ? vidaMaxima : 1),
      vida_(vidaMaxima > 0 ? vidaMaxima : 1),
      ataque_(ataque),
      defensa_(defensa) {
}

Personaje::~Personaje() {
    // No hay memoria dinamica propia en esta clase, pero el destructor
    // tiene que existir y ser virtual para que funcione la herencia.
}

const std::string& Personaje::nombre() const { return nombre_; }
int Personaje::vida() const                  { return vida_; }
int Personaje::vidaMaxima() const            { return vidaMaxima_; }
int Personaje::ataque() const                { return ataque_; }
int Personaje::defensa() const               { return defensa_; }

bool Personaje::estaVivo() const {
    return vida_ > 0;
}

int Personaje::recibirDanio(int danio) {
    if (danio < 0) {
        danio = 0;
    }
    if (danio > vida_) {
        danio = vida_;   // no resto mas vida de la que queda
    }
    vida_ -= danio;
    return danio;
}

void Personaje::curar(int puntos) {
    if (puntos <= 0) {
        return;
    }
    vida_ += puntos;
    if (vida_ > vidaMaxima_) {
        vida_ = vidaMaxima_;
    }
}

void Personaje::restaurarVida() {
    vida_ = vidaMaxima_;
}
