#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "Item.h"
#include <string>

// ------------------------------------------------------------------
// MEMORIA DINAMICA
// ------------------------------------------------------------------
// Esta clase guarda los items en un arreglo dinamico (Item* pedido con new[]).
// Cuando se llena, pide un arreglo mas grande, copia todo y libera el viejo.
//
// Como la clase administra memoria propia, implementa la REGLA DE TRES:
//   1. destructor        -> libera la memoria
//   2. constructor copia -> hace una copia PROFUNDA (no comparte el puntero)
//   3. operator=         -> idem, y libera lo que tenia antes
//
// Si no estuvieran los tres, copiar un Inventario copiaria el puntero y dos
// objetos terminarian liberando la misma memoria (doble delete = crash).
// ------------------------------------------------------------------
class Inventario {
private:
    Item* items_;       // arreglo dinamico
    int cantidad_;      // cuantos items hay realmente
    int capacidad_;     // cuantos entran sin volver a pedir memoria

    void redimensionar(int nuevaCapacidad);

public:
    explicit Inventario(int capacidadInicial = 4);   // constructor
    Inventario(const Inventario& otro);              // constructor copia
    Inventario& operator=(const Inventario& otro);   // asignacion
    ~Inventario();                                   // destructor

    bool agregar(const Item& item);
    bool quitar(int indice);
    const Item& obtener(int indice) const;

    int cantidad() const;
    int capacidad() const;
    bool vacio() const;

    void mostrar() const;
    void vaciar();
};

#endif // INVENTARIO_H
