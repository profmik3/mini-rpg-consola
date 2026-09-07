#include "Juego.h"
#include "Utiles.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

// ------------------------------------------------------------------
// Helpers internos (static = solo visibles en este archivo)
// ------------------------------------------------------------------

// Corta una linea por ';' y deja las partes en 'destino'.
// Devuelve cuantas partes encontro.
static int separar(const std::string& linea, char separador,
                   std::string destino[], int maximo) {
    std::stringstream ss(linea);
    std::string parte;
    int cantidad = 0;
    while (cantidad < maximo && std::getline(ss, parte, separador)) {
        destino[cantidad] = parte;
        ++cantidad;
    }
    return cantidad;
}

// true si la linea esta vacia o es un comentario (#).
static bool lineaIgnorable(const std::string& linea) {
    for (std::size_t i = 0; i < linea.size(); ++i) {
        char c = linea[i];
        if (c == '#') return true;
        if (c != ' ' && c != '\t' && c != '\r') return false;
    }
    return true;
}

static int aEntero(const std::string& texto, int porDefecto) {
    std::stringstream ss(texto);
    int valor = 0;
    if (ss >> valor) {
        return valor;
    }
    return porDefecto;
}

// ------------------------------------------------------------------
// Construccion y destruccion
// ------------------------------------------------------------------

Juego::Juego()
    : heroe_(nullptr),
      plantillasEnemigos_(nullptr),
      cantidadEnemigos_(0),
      catalogoItems_(nullptr),
      cantidadItems_(0),
      piso_(1),
      enJuego_(false) {
}

Juego::~Juego() {
    // A cada new le corresponde un delete, y a cada new[] un delete[].
    delete heroe_;
    delete[] plantillasEnemigos_;
    delete[] catalogoItems_;
}

// ------------------------------------------------------------------
// Archivos
// ------------------------------------------------------------------

// El ejecutable puede quedar en la raiz del proyecto o dentro de build/,
// asi que pruebo las rutas mas probables.
std::string Juego::rutaDeDatos(const std::string& archivo) {
    const std::string candidatas[] = {
        "data/" + archivo,
        "../data/" + archivo,
        "../../data/" + archivo,
        archivo
    };

    for (int i = 0; i < 4; ++i) {
        std::ifstream prueba(candidatas[i].c_str());
        if (prueba.is_open()) {
            return candidatas[i];
        }
    }
    return "data/" + archivo;   // devuelvo la esperada para que el error sea claro
}

bool Juego::cargarEnemigos() {
    std::string ruta = rutaDeDatos("enemigos.txt");

    // PRIMERA PASADA: cuento las lineas utiles para saber cuanta memoria pedir.
    // Abro el archivo, lo recorro entero y lo cierro. Despues lo vuelvo a abrir.
    // Es mas simple y confiable que rebobinar el mismo stream con seekg().
    int total = 0;
    {
        std::ifstream conteo(ruta.c_str());
        if (!conteo.is_open()) {
            std::cout << "  ERROR: no pude abrir " << ruta << "\n";
            return false;
        }
        std::string linea;
        while (std::getline(conteo, linea)) {
            if (!lineaIgnorable(linea)) {
                ++total;
            }
        }
    }

    if (total == 0) {
        std::cout << "  ERROR: " << ruta << " no tiene enemigos.\n";
        return false;
    }

    // SEGUNDA PASADA: ahora si cargo los datos.
    std::ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        std::cout << "  ERROR: no pude reabrir " << ruta << "\n";
        return false;
    }

    std::string linea;
    delete[] plantillasEnemigos_;
    plantillasEnemigos_ = new Enemigo[total];
    cantidadEnemigos_ = 0;

    std::string partes[6];
    while (std::getline(archivo, linea) && cantidadEnemigos_ < total) {
        if (lineaIgnorable(linea)) {
            continue;
        }
        if (separar(linea, ';', partes, 6) == 6) {
            plantillasEnemigos_[cantidadEnemigos_] = Enemigo(
                partes[0],
                aEntero(partes[1], 10),
                aEntero(partes[2], 3),
                aEntero(partes[3], 0),
                aEntero(partes[4], 1),
                aEntero(partes[5], 1));
            ++cantidadEnemigos_;
        }
    }

    return cantidadEnemigos_ > 0;
}

bool Juego::cargarItems() {
    std::string ruta = rutaDeDatos("items.txt");

    // Mismo esquema que cargarEnemigos: cuento en una pasada, cargo en otra.
    int total = 0;
    {
        std::ifstream conteo(ruta.c_str());
        if (!conteo.is_open()) {
            std::cout << "  ERROR: no pude abrir " << ruta << "\n";
            return false;
        }
        std::string linea;
        while (std::getline(conteo, linea)) {
            if (!lineaIgnorable(linea)) {
                ++total;
            }
        }
    }

    if (total == 0) {
        std::cout << "  ERROR: " << ruta << " no tiene items.\n";
        return false;
    }

    std::ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        std::cout << "  ERROR: no pude reabrir " << ruta << "\n";
        return false;
    }

    std::string linea;
    delete[] catalogoItems_;
    catalogoItems_ = new Item[total];
    cantidadItems_ = 0;

    std::string partes[3];
    while (std::getline(archivo, linea) && cantidadItems_ < total) {
        if (lineaIgnorable(linea)) {
            continue;
        }
        if (separar(linea, ';', partes, 3) == 3) {
            catalogoItems_[cantidadItems_] = Item(
                partes[0],
                textoATipoItem(partes[1]),
                aEntero(partes[2], 1));
            ++cantidadItems_;
        }
    }

    return cantidadItems_ > 0;
}

void Juego::guardarPartida() const {
    if (heroe_ == nullptr) {
        return;
    }

    std::ofstream archivo("guardado.txt");
    if (!archivo.is_open()) {
        std::cout << "  No pude guardar la partida.\n";
        return;
    }

    archivo << heroe_->nombre() << "\n";
    archivo << heroe_->nivel() << ";"
            << heroe_->experiencia() << ";"
            << heroe_->oro() << ";"
            << heroe_->vida() << ";"
            << heroe_->vidaMaxima() << ";"
            << heroe_->ataque() << ";"
            << heroe_->defensa() << ";"
            << piso_ << "\n";

    const Inventario& mochila = heroe_->mochila();
    archivo << mochila.cantidad() << "\n";
    for (int i = 0; i < mochila.cantidad(); ++i) {
        const Item& item = mochila.obtener(i);
        archivo << item.nombre() << ";"
                << tipoItemATexto(item.tipo()) << ";"
                << item.valor() << "\n";
    }

    std::cout << "  Partida guardada en guardado.txt\n";
}

bool Juego::cargarPartida() {
    std::ifstream archivo("guardado.txt");
    if (!archivo.is_open()) {
        std::cout << "  No hay ninguna partida guardada.\n";
        return false;
    }

    std::string nombre;
    if (!std::getline(archivo, nombre) || nombre.empty()) {
        std::cout << "  El archivo de guardado esta corrupto.\n";
        return false;
    }

    std::string linea;
    if (!std::getline(archivo, linea)) {
        std::cout << "  El archivo de guardado esta incompleto.\n";
        return false;
    }

    std::string partes[8];
    if (separar(linea, ';', partes, 8) != 8) {
        std::cout << "  El archivo de guardado esta corrupto.\n";
        return false;
    }

    delete heroe_;
    heroe_ = new Heroe(nombre);
    heroe_->limpiarMochila();
    heroe_->restaurarDesdeArchivo(
        aEntero(partes[0], 1),
        aEntero(partes[1], 0),
        aEntero(partes[2], 0),
        aEntero(partes[3], 1),
        aEntero(partes[4], 40),
        aEntero(partes[5], 8),
        aEntero(partes[6], 3),
        aEntero(partes[7], 1));
    piso_ = aEntero(partes[7], 1);
    if (piso_ < 1) {
        piso_ = 1;
    }

    // Items guardados
    if (std::getline(archivo, linea)) {
        int cantidad = aEntero(linea, 0);
        std::string itemPartes[3];
        for (int i = 0; i < cantidad && std::getline(archivo, linea); ++i) {
            if (separar(linea, ';', itemPartes, 3) == 3) {
                heroe_->agregarItemCrudo(Item(itemPartes[0],
                                              textoATipoItem(itemPartes[1]),
                                              aEntero(itemPartes[2], 1)));
            }
        }
    }

    std::cout << "  Partida cargada: " << heroe_->ficha()
              << " en el piso " << piso_ << ".\n";
    return true;
}

void Juego::registrarEnRanking() const {
    if (heroe_ == nullptr) {
        return;
    }
    // ios::app abre el archivo en modo "agregar al final" sin borrar lo anterior.
    std::ofstream archivo("ranking.txt", std::ios::app);
    if (!archivo.is_open()) {
        return;
    }
    archivo << heroe_->nombre() << ";"
            << heroe_->nivel() << ";"
            << heroe_->pisoMasProfundo() << "\n";
}

void Juego::mostrarRanking() const {
    std::ifstream archivo("ranking.txt");
    utiles::titulo("RANKING");

    if (!archivo.is_open()) {
        std::cout << "  Todavia no hay partidas registradas.\n";
        return;
    }

    std::string linea;
    std::string partes[3];
    int fila = 0;
    while (std::getline(archivo, linea)) {
        if (lineaIgnorable(linea)) {
            continue;
        }
        if (separar(linea, ';', partes, 3) == 3) {
            ++fila;
            std::cout << "  " << fila << ") " << partes[0]
                      << " - nivel " << partes[1]
                      << " - piso " << partes[2] << "\n";
        }
    }

    if (fila == 0) {
        std::cout << "  Todavia no hay partidas registradas.\n";
    }
}

// ------------------------------------------------------------------
// Flujo del juego
// ------------------------------------------------------------------

void Juego::ejecutar() {
    if (!cargarEnemigos() || !cargarItems()) {
        std::cout << "\n  No se pudieron cargar los datos del juego.\n"
                  << "  El programa busca la carpeta 'data' a partir de donde se ejecuta.\n";

        // Diagnostico: muestro desde donde se esta ejecutando y que hay ahi.
        std::error_code ec;
        std::filesystem::path aqui = std::filesystem::current_path(ec);
        if (!ec) {
            std::cout << "\n  Se esta ejecutando desde:\n    " << aqui.string() << "\n";
            std::cout << "  Contenido de esa carpeta:\n";
            for (const auto& entrada : std::filesystem::directory_iterator(aqui, ec)) {
                std::cout << "    " << entrada.path().filename().string()
                          << (entrada.is_directory() ? "  <carpeta>" : "") << "\n";
            }
        }

        utiles::pausa();
        return;
    }
    menuPrincipal();
}

void Juego::menuPrincipal() {
    bool salir = false;

    while (!salir) {
        utiles::limpiarPantalla();
        utiles::titulo("LA MAZMORRA DE LOS SIETE PISOS");
        std::cout << "\n  1) Nueva partida\n"
                  << "  2) Continuar partida guardada\n"
                  << "  3) Ver ranking\n"
                  << "  4) Salir\n\n";

        int opcion = utiles::leerEntero("  Elegi una opcion: ", 1, 4);

        switch (opcion) {
            case 1:
                nuevaPartida();
                break;
            case 2:
                if (cargarPartida()) {
                    utiles::pausa();
                    bucleMazmorra();
                } else {
                    utiles::pausa();
                }
                break;
            case 3:
                mostrarRanking();
                utiles::pausa();
                break;
            case 4:
                salir = true;
                std::cout << "\n  Hasta la proxima.\n";
                break;
        }
    }
}

void Juego::nuevaPartida() {
    utiles::limpiarPantalla();
    utiles::titulo("NUEVA PARTIDA");

    std::string nombre = utiles::leerTexto("\n  Nombre de tu heroe: ");

    delete heroe_;                  // por si ya habia una partida en curso
    heroe_ = new Heroe(nombre);
    piso_ = 1;

    std::cout << "\n  Bienvenido, " << nombre << ".\n"
              << "  Baja lo mas profundo que puedas. Cada piso es mas duro.\n";
    utiles::pausa();

    bucleMazmorra();
}

Evento Juego::sortearEvento() const {
    int tirada = utiles::azar(1, 100);
    if (tirada <= 65) return Evento::Combate;
    if (tirada <= 88) return Evento::Tesoro;
    return Evento::Descanso;
}

void Juego::bucleMazmorra() {
    enJuego_ = true;

    while (enJuego_ && heroe_ != nullptr && heroe_->estaVivo()) {
        heroe_->registrarPiso(piso_);

        utiles::limpiarPantalla();
        utiles::titulo("PISO " + std::to_string(piso_));
        heroe_->mostrarEstado();

        std::cout << "\n  1) Bajar al siguiente piso\n"
                  << "  2) Revisar la mochila\n"
                  << "  3) Guardar y volver al menu\n"
                  << "  4) Abandonar la partida\n\n";

        int opcion = utiles::leerEntero("  Que haces?: ", 1, 4);

        if (opcion == 1) {
            std::cout << "\n  Bajas las escaleras...\n\n";
            Evento evento = sortearEvento();
            switch (evento) {
                case Evento::Combate:  combate();  break;
                case Evento::Tesoro:   tesoro();   break;
                case Evento::Descanso: descanso(); break;
            }

            if (heroe_->estaVivo()) {
                ++piso_;
                utiles::pausa();
            } else {
                muerte();
            }
        } else if (opcion == 2) {
            abrirMochila();
        } else if (opcion == 3) {
            guardarPartida();
            utiles::pausa();
            enJuego_ = false;
        } else {
            std::cout << "\n  Abandonas la mazmorra.\n";
            registrarEnRanking();
            utiles::pausa();
            enJuego_ = false;
        }
    }
}

void Juego::combate() {
    // Elijo una plantilla al azar y la escalo segun el piso.
    int indice = utiles::azar(0, cantidadEnemigos_ - 1);
    Enemigo enemigo = plantillasEnemigos_[indice].escalado(piso_);

    utiles::titulo("COMBATE: " + enemigo.nombre());

    bool defendiendo = false;
    bool huyo = false;

    while (heroe_->estaVivo() && enemigo.estaVivo() && !huyo) {
        std::cout << "\n";
        utiles::barra("  " + heroe_->nombre() + " ", heroe_->vida(), heroe_->vidaMaxima());
        utiles::barra("  " + enemigo.nombre() + " ", enemigo.vida(), enemigo.vidaMaxima());

        std::cout << "\n  1) Atacar\n"
                  << "  2) Defender (mitad de danio recibido este turno)\n"
                  << "  3) Usar item\n"
                  << "  4) Huir\n\n";

        Accion accion = static_cast<Accion>(utiles::leerEntero("  Accion: ", 1, 4));
        defendiendo = false;

        // --- turno del heroe ---
        switch (accion) {
            case Accion::Atacar: {
                // POLIMORFISMO: calcularAtaque() es virtual, se ejecuta la
                // version de Heroe porque el objeto real es un Heroe.
                int golpe = heroe_->calcularAtaque() - enemigo.defensa();
                if (golpe < 1) golpe = 1;
                int hecho = enemigo.recibirDanio(golpe);
                std::cout << "\n  Atacas y haces " << hecho << " de danio.\n";
                break;
            }
            case Accion::Defender:
                defendiendo = true;
                std::cout << "\n  Te cubres detras del escudo.\n";
                break;

            case Accion::UsarItem: {
                if (heroe_->mochila().vacio()) {
                    std::cout << "\n  No tenes nada en la mochila.\n";
                    break;
                }
                std::cout << "\n";
                heroe_->mochila().mostrar();
                int cual = utiles::leerEntero("  Cual usas (0 para cancelar): ",
                                              0, heroe_->mochila().cantidad());
                if (cual > 0) {
                    std::cout << "\n";
                    heroe_->usarItem(cual - 1);
                }
                break;
            }
            case Accion::Huir: {
                if (utiles::azar(1, 100) <= 45) {
                    std::cout << "\n  Lograste escapar.\n";
                    huyo = true;
                } else {
                    std::cout << "\n  No pudiste escapar.\n";
                }
                break;
            }
        }

        if (huyo || !enemigo.estaVivo()) {
            break;
        }

        // --- turno del enemigo ---
        int golpe = enemigo.calcularAtaque() - heroe_->defensa();
        if (golpe < 1) golpe = 1;
        if (defendiendo) {
            golpe = golpe / 2;
            if (golpe < 1) golpe = 1;
        }
        int recibido = heroe_->recibirDanio(golpe);
        std::cout << "  " << enemigo.nombre() << " te hace "
                  << recibido << " de danio.\n";
    }

    if (!enemigo.estaVivo()) {
        std::cout << "\n  Derrotaste a " << enemigo.nombre() << "!\n";
        std::cout << "  Ganas " << enemigo.experienciaQueDa() << " de experiencia y "
                  << enemigo.oroQueDa() << " de oro.\n";
        heroe_->ganarOro(enemigo.oroQueDa());
        heroe_->ganarExperiencia(enemigo.experienciaQueDa());
    }
}

void Juego::tesoro() {
    utiles::titulo("TESORO");

    int indice = utiles::azar(0, cantidadItems_ - 1);
    const Item& encontrado = catalogoItems_[indice];

    std::cout << "\n  Encontras un cofre con: " << encontrado.descripcion() << "\n";

    if (heroe_->guardarItem(encontrado)) {
        std::cout << "  Lo guardas en la mochila.\n";
    } else {
        std::cout << "  La mochila esta llena, lo dejas donde estaba.\n";
    }

    int oro = utiles::azar(3, 10) * piso_;
    heroe_->ganarOro(oro);
    std::cout << "  Ademas juntas " << oro << " de oro.\n";
}

void Juego::descanso() {
    utiles::titulo("DESCANSO");

    int curacion = heroe_->vidaMaxima() / 3;
    int antes = heroe_->vida();
    heroe_->curar(curacion);

    std::cout << "\n  Encontras una fogata y descansas un rato.\n"
              << "  Recuperas " << (heroe_->vida() - antes) << " de vida.\n";
}

void Juego::abrirMochila() {
    utiles::limpiarPantalla();
    utiles::titulo("MOCHILA");

    std::cout << "\n";
    heroe_->mochila().mostrar();
    std::cout << "\n  Espacio: " << heroe_->mochila().cantidad()
              << "/" << heroe_->mochila().capacidad() << "\n\n";

    if (heroe_->mochila().vacio()) {
        utiles::pausa();
        return;
    }

    int cual = utiles::leerEntero("  Cual usas (0 para volver): ",
                                  0, heroe_->mochila().cantidad());
    if (cual > 0) {
        std::cout << "\n";
        heroe_->usarItem(cual - 1);
    }
    utiles::pausa();
}

void Juego::muerte() {
    utiles::linea('*');
    std::cout << "  MORISTE en el piso " << piso_ << ".\n";
    std::cout << "  " << heroe_->nombre() << " llego al nivel "
              << heroe_->nivel() << ".\n";
    utiles::linea('*');

    registrarEnRanking();
    utiles::pausa();
    enJuego_ = false;
}
