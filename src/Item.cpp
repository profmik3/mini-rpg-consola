#include "Item.h"

std::string tipoItemATexto(TipoItem tipo) {
    switch (tipo) {
        case TipoItem::Pocion:   return "Pocion";
        case TipoItem::Arma:     return "Arma";
        case TipoItem::Armadura: return "Armadura";
        default:                 return "Desconocido";
    }
}

TipoItem textoATipoItem(const std::string& texto) {
    if (texto == "Pocion")   return TipoItem::Pocion;
    if (texto == "Arma")     return TipoItem::Arma;
    if (texto == "Armadura") return TipoItem::Armadura;
    return TipoItem::Desconocido;
}

// Lista de inicializacion: asigna los atributos antes de entrar al cuerpo
// del constructor. Es la forma correcta (y mas eficiente) de inicializar.
Item::Item()
    : nombre_("Item vacio"), tipo_(TipoItem::Desconocido), valor_(0) {
}

Item::Item(const std::string& nombre, TipoItem tipo, int valor)
    : nombre_(nombre), tipo_(tipo), valor_(valor) {
}

const std::string& Item::nombre() const {
    return nombre_;
}

TipoItem Item::tipo() const {
    return tipo_;
}

int Item::valor() const {
    return valor_;
}

std::string Item::descripcion() const {
    std::string efecto;
    switch (tipo_) {
        case TipoItem::Pocion:   efecto = "cura " + std::to_string(valor_) + " de vida"; break;
        case TipoItem::Arma:     efecto = "+" + std::to_string(valor_) + " de ataque";   break;
        case TipoItem::Armadura: efecto = "+" + std::to_string(valor_) + " de defensa";  break;
        default:                 efecto = "sin efecto";                                  break;
    }
    return nombre_ + " (" + tipoItemATexto(tipo_) + ": " + efecto + ")";
}
