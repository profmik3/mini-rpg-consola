#include "Heroe.h"
#include "Utiles.h"

#include <iostream>

Heroe::Heroe(const std::string& nombre)
    : Personaje(nombre, 40, 8, 3),   // llamo al constructor de la clase base
      nivel_(1),
      experiencia_(0),
      oro_(0),
      pisoMasProfundo_(0),
      mochila_(4) {
    // Equipo inicial
    mochila_.agregar(Item("Pocion chica", TipoItem::Pocion, 15));
    mochila_.agregar(Item("Pocion chica", TipoItem::Pocion, 15));
}

int Heroe::nivel() const            { return nivel_; }
int Heroe::experiencia() const      { return experiencia_; }
int Heroe::oro() const              { return oro_; }
int Heroe::pisoMasProfundo() const  { return pisoMasProfundo_; }

const Inventario& Heroe::mochila() const {
    return mochila_;
}

int Heroe::experienciaNecesaria() const {
    return nivel_ * 20;
}

void Heroe::ganarExperiencia(int cantidad) {
    if (cantidad <= 0) {
        return;
    }
    experiencia_ += cantidad;

    // Puede subir mas de un nivel de una sola vez, por eso es un while.
    while (experiencia_ >= experienciaNecesaria()) {
        experiencia_ -= experienciaNecesaria();
        ++nivel_;
        vidaMaxima_ += 8;
        ataque_ += 2;
        defensa_ += 1;
        restaurarVida();

        std::cout << "\n  *** SUBISTE AL NIVEL " << nivel_ << " ***\n";
        std::cout << "  Vida maxima +8, ataque +2, defensa +1. Vida restaurada.\n";
    }
}

void Heroe::ganarOro(int cantidad) {
    if (cantidad > 0) {
        oro_ += cantidad;
    }
}

void Heroe::gastarOro(int cantidad) {
    oro_ -= cantidad;
    if (oro_ < 0) {
        oro_ = 0;
    }
}

void Heroe::registrarPiso(int piso) {
    if (piso > pisoMasProfundo_) {
        pisoMasProfundo_ = piso;
    }
}

bool Heroe::guardarItem(const Item& item) {
    return mochila_.agregar(item);
}

void Heroe::equipar(const Item& item) {
    if (item.tipo() == TipoItem::Arma) {
        ataque_ += item.valor();
    } else if (item.tipo() == TipoItem::Armadura) {
        defensa_ += item.valor();
    }
}

bool Heroe::usarItem(int indice) {
    if (indice < 0 || indice >= mochila_.cantidad()) {
        return false;
    }

    // Copio el item ANTES de sacarlo de la mochila: si tomara una referencia,
    // quedaria colgando cuando quitar() corra los elementos.
    Item item = mochila_.obtener(indice);

    switch (item.tipo()) {
        case TipoItem::Pocion: {
            int antes = vida_;
            curar(item.valor());
            std::cout << "  Usaste " << item.nombre() << ": recuperaste "
                      << (vida_ - antes) << " de vida.\n";
            break;
        }
        case TipoItem::Arma:
            equipar(item);
            std::cout << "  Equipaste " << item.nombre()
                      << ": ataque +" << item.valor() << ".\n";
            break;
        case TipoItem::Armadura:
            equipar(item);
            std::cout << "  Equipaste " << item.nombre()
                      << ": defensa +" << item.valor() << ".\n";
            break;
        default:
            std::cout << "  Ese item no hace nada.\n";
            break;
    }

    mochila_.quitar(indice);
    return true;
}

// Implementacion propia del metodo virtual puro de la clase base.
int Heroe::calcularAtaque() const {
    // El heroe pega entre el 80% y el 120% de su ataque.
    int minimo = (ataque_ * 8) / 10;
    int maximo = (ataque_ * 12) / 10;
    if (minimo < 1) minimo = 1;
    if (maximo < minimo) maximo = minimo;
    return utiles::azar(minimo, maximo);
}

std::string Heroe::ficha() const {
    return nombre_ + " (nivel " + std::to_string(nivel_) + ")";
}

void Heroe::mostrarEstado() const {
    utiles::linea('-');
    std::cout << "  " << ficha() << "\n";
    utiles::barra("  Vida ", vida_, vidaMaxima_);
    utiles::barra("  Exp  ", experiencia_, experienciaNecesaria());
    std::cout << "  Ataque: " << ataque_
              << "   Defensa: " << defensa_
              << "   Oro: " << oro_ << "\n";
    utiles::linea('-');
}

void Heroe::restaurarDesdeArchivo(int nivel, int experiencia, int oro, int vida,
                                  int vidaMaxima, int ataque, int defensa, int piso) {
    nivel_ = nivel > 0 ? nivel : 1;
    experiencia_ = experiencia >= 0 ? experiencia : 0;
    oro_ = oro >= 0 ? oro : 0;
    vidaMaxima_ = vidaMaxima > 0 ? vidaMaxima : 1;
    vida_ = (vida > 0 && vida <= vidaMaxima_) ? vida : vidaMaxima_;
    ataque_ = ataque > 0 ? ataque : 1;
    defensa_ = defensa >= 0 ? defensa : 0;
    pisoMasProfundo_ = piso >= 0 ? piso : 0;
}

void Heroe::agregarItemCrudo(const Item& item) {
    mochila_.agregar(item);
}

void Heroe::limpiarMochila() {
    mochila_.vaciar();
}
