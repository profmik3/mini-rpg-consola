#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <string>

// ------------------------------------------------------------------
// HERENCIA - CLASE BASE ABSTRACTA
// ------------------------------------------------------------------
// Personaje define lo que TODO personaje tiene (nombre, vida, ataque,
// defensa) y lo que todo personaje sabe hacer.
//
// Tiene un metodo virtual puro (= 0), asi que es ABSTRACTA: no se puede
// crear un Personaje "suelto", solo Heroe o Enemigo, que son sus hijos.
//
// Los atributos son 'protected': las clases hijas los ven, el resto del
// programa no.
// ------------------------------------------------------------------
class Personaje {
protected:
    std::string nombre_;
    int vidaMaxima_;
    int vida_;
    int ataque_;
    int defensa_;

public:
    Personaje(const std::string& nombre, int vidaMaxima, int ataque, int defensa);

    // DESTRUCTOR VIRTUAL: imprescindible al usar herencia con punteros.
    // Sin el, hacer 'delete' sobre un Personaje* que en realidad apunta a un
    // Heroe no llamaria al destructor de Heroe y se perderia memoria.
    virtual ~Personaje();

    const std::string& nombre() const;
    int vida() const;
    int vidaMaxima() const;
    int ataque() const;
    int defensa() const;

    bool estaVivo() const;

    // Aplica el danio ya calculado y devuelve cuanto quito realmente.
    int recibirDanio(int danio);
    void curar(int puntos);
    void restaurarVida();

    // METODOS VIRTUALES PUROS: cada hija los implementa a su manera.
    // Esto es POLIMORFISMO: llamo al mismo metodo y se ejecuta la version
    // que corresponde al objeto real.
    virtual int calcularAtaque() const = 0;
    virtual std::string ficha() const = 0;
};

#endif // PERSONAJE_H
