#include "Inventario.h"

#include <iostream>

static const int CAPACIDAD_MAXIMA = 64;

Inventario::Inventario(int capacidadInicial)
    : items_(nullptr), cantidad_(0), capacidad_(0) {
    if (capacidadInicial < 1) {
        capacidadInicial = 1;
    }
    // new[] reserva memoria en el heap para 'capacidadInicial' items.
    items_ = new Item[capacidadInicial];
    capacidad_ = capacidadInicial;
}

// CONSTRUCTOR COPIA: pide su propia memoria y copia elemento por elemento.
// Esto es una copia PROFUNDA. Si solo hicieramos items_ = otro.items_
// (copia superficial) los dos objetos apuntarian al mismo arreglo.
Inventario::Inventario(const Inventario& otro)
    : items_(new Item[otro.capacidad_]),
      cantidad_(otro.cantidad_),
      capacidad_(otro.capacidad_) {
    for (int i = 0; i < cantidad_; ++i) {
        items_[i] = otro.items_[i];
    }
}

Inventario& Inventario::operator=(const Inventario& otro) {
    // Autoasignacion (inv = inv): si no lo controlo, borro la memoria
    // que estoy por copiar.
    if (this == &otro) {
        return *this;
    }

    delete[] items_;   // libero lo viejo

    capacidad_ = otro.capacidad_;
    cantidad_ = otro.cantidad_;
    items_ = new Item[capacidad_];
    for (int i = 0; i < cantidad_; ++i) {
        items_[i] = otro.items_[i];
    }
    return *this;
}

// DESTRUCTOR: se ejecuta solo cuando el objeto deja de existir.
// A cada new[] le corresponde un delete[].
Inventario::~Inventario() {
    delete[] items_;
    items_ = nullptr;
}

void Inventario::redimensionar(int nuevaCapacidad) {
    if (nuevaCapacidad <= capacidad_) {
        return;
    }
    if (nuevaCapacidad > CAPACIDAD_MAXIMA) {
        nuevaCapacidad = CAPACIDAD_MAXIMA;
    }

    Item* nuevo = new Item[nuevaCapacidad];
    for (int i = 0; i < cantidad_; ++i) {
        nuevo[i] = items_[i];
    }
    delete[] items_;
    items_ = nuevo;
    capacidad_ = nuevaCapacidad;
}

bool Inventario::agregar(const Item& item) {
    if (cantidad_ >= CAPACIDAD_MAXIMA) {
        return false;   // mochila llena
    }
    if (cantidad_ == capacidad_) {
        redimensionar(capacidad_ * 2);
    }
    items_[cantidad_] = item;
    ++cantidad_;
    return true;
}

bool Inventario::quitar(int indice) {
    if (indice < 0 || indice >= cantidad_) {
        return false;
    }
    // Corro todos los siguientes un lugar hacia atras para no dejar huecos.
    for (int i = indice; i < cantidad_ - 1; ++i) {
        items_[i] = items_[i + 1];
    }
    --cantidad_;
    return true;
}

const Item& Inventario::obtener(int indice) const {
    return items_[indice];
}

int Inventario::cantidad() const {
    return cantidad_;
}

int Inventario::capacidad() const {
    return capacidad_;
}

bool Inventario::vacio() const {
    return cantidad_ == 0;
}

void Inventario::mostrar() const {
    if (vacio()) {
        std::cout << "  (la mochila esta vacia)\n";
        return;
    }
    for (int i = 0; i < cantidad_; ++i) {
        std::cout << "  " << (i + 1) << ") " << items_[i].descripcion() << "\n";
    }
}

void Inventario::vaciar() {
    cantidad_ = 0;
}
