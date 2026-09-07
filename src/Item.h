#ifndef ITEM_H
#define ITEM_H

#include <string>

// ENUMERADOR FUERTE (enum class).
// A diferencia del enum tradicional, los valores estan "dentro" del tipo:
// se escribe TipoItem::Pocion y no se convierte solo a int. Eso evita errores.
enum class TipoItem {
    Pocion,     // cura vida
    Arma,       // sube el ataque de forma permanente
    Armadura,   // sube la defensa de forma permanente
    Desconocido
};

std::string tipoItemATexto(TipoItem tipo);
TipoItem textoATipoItem(const std::string& texto);

// Clase simple: solo guarda datos y los expone por getters.
// Los atributos son privados (ENCAPSULAMIENTO): nadie puede modificarlos
// desde afuera sin pasar por la interfaz publica de la clase.
class Item {
private:
    std::string nombre_;
    TipoItem tipo_;
    int valor_;   // cuanto cura / cuanto ataque suma / cuanta defensa suma

public:
    Item();                                                     // constructor por defecto
    Item(const std::string& nombre, TipoItem tipo, int valor);  // constructor con parametros

    const std::string& nombre() const;
    TipoItem tipo() const;
    int valor() const;

    std::string descripcion() const;
};

#endif // ITEM_H
