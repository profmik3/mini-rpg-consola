# La Mazmorra de los Siete Pisos

Mini RPG por turnos para consola, escrito en C++ sin librerías externas.

Bajás piso por piso, peleás contra lo que aparece, juntás items y oro, y subís de nivel.
Cuanto más profundo llegás, más fuertes son los enemigos. Podés guardar la partida y
retomarla después; las corridas quedan anotadas en un ranking.

Es un proyecto de práctica: está escrito a propósito para repasar los temas de
**Programación 2 / Laboratorio 2** (memoria dinámica, clases, encapsulamiento,
composición, herencia, enumeradores y archivos).

---

## Cómo compilarlo y jugar

Necesitás un compilador de C++ con soporte para C++17 (el `g++` que trae MinGW alcanza).

### Opción 1 — Windows, doble clic

```
compilar.bat
```

Compila y arranca el juego. Si el `.bat` se cierra solo, abrí una terminal y corré
el comando de la opción 2 para ver el error.

### Opción 2 — g++ a mano

Parado en la carpeta del proyecto:

```bash
g++ -std=c++17 -Wall -Wextra -o mazmorra src/*.cpp
./mazmorra
```

En Windows el ejecutable se llama `mazmorra.exe`.

### Opción 3 — CMake

```bash
cmake -B build
cmake --build build
./mazmorra
```

### Opción 4 — ZinjaI

Creá un proyecto nuevo, agregá todos los `.cpp` de `src/` y configurá el estándar
en C++17. **Importante:** el ejecutable tiene que correr desde la carpeta del
proyecto para que encuentre `data/`.

> Si al arrancar ves `ERROR: no pude abrir data/enemigos.txt`, es que lo estás
> ejecutando desde otra carpeta. Hacé `cd` a la raíz del proyecto y probá de nuevo.

---

## Estructura

```
mini-rpg-consola/
├── src/
│   ├── main.cpp          punto de entrada
│   ├── Utiles.h/.cpp     azar, lectura segura por teclado, barras, limpiar pantalla
│   ├── Item.h/.cpp       un objeto (poción, arma, armadura) + enum TipoItem
│   ├── Inventario.h/.cpp arreglo dinámico de items (regla de tres)
│   ├── Personaje.h/.cpp  clase base abstracta
│   ├── Heroe.h/.cpp      hereda de Personaje, tiene un Inventario
│   ├── Enemigo.h/.cpp    hereda de Personaje
│   └── Juego.h/.cpp      menús, combate, eventos, guardado y ranking
├── data/
│   ├── enemigos.txt      enemigos base (se editan sin recompilar)
│   └── items.txt         catálogo de items
├── CMakeLists.txt
└── compilar.bat
```

El juego genera dos archivos al jugar, `guardado.txt` y `ranking.txt`. Están en el
`.gitignore` porque son tuyos, no del proyecto.

---

## Dónde está cada tema de la materia

Esta es la parte útil para estudiar: cada tema del programa tiene un lugar concreto
en el código donde mirarlo.

| Tema | Dónde | Qué mirar |
|---|---|---|
| **Memoria dinámica** | `Inventario.cpp` | `new[]` / `delete[]`, `redimensionar()` copia a un arreglo más grande y libera el viejo |
| **Regla de tres** | `Inventario.cpp` | destructor, constructor copia y `operator=`, con copia profunda y control de autoasignación |
| **Encapsulamiento** | todas las clases | atributos `private`, acceso solo por getters; `Heroe` expone su mochila como `const` para que nadie la reemplace |
| **Composición** | `Heroe.h` | `Inventario mochila_;` — el héroe *tiene un* inventario |
| **Herencia** | `Personaje.h`, `Heroe.h`, `Enemigo.h` | `Heroe` y `Enemigo` *son un* `Personaje` |
| **Clase abstracta** | `Personaje.h` | `virtual int calcularAtaque() const = 0;` — no se puede instanciar `Personaje` solo |
| **Polimorfismo** | `Juego.cpp`, en `combate()` | se llama `calcularAtaque()` y se ejecuta la versión del objeto real |
| **Destructor virtual** | `Personaje.h` | sin él, borrar un `Personaje*` que apunta a un `Heroe` pierde memoria |
| **Enumeradores** | `Item.h`, `Juego.h` | `enum class TipoItem`, `Accion`, `Evento` |
| **Archivos** | `Juego.cpp` | `ifstream` para leer los datos, `ofstream` para guardar, `ios::app` para el ranking |

### Cosas para probar si querés practicar

Ordenadas de más fácil a más difícil:

1. Agregá un enemigo nuevo en `data/enemigos.txt`. No hace falta recompilar.
2. Agregá un tipo de item nuevo (por ejemplo `Amuleto`) al `enum class TipoItem` y
   hacé que el compilador te guíe: te va a marcar cada `switch` que falta cubrir.
3. Hacé que el ranking se ordene de mayor a menor piso antes de mostrarlo.
4. Agregá una tienda: gastar oro entre piso y piso para comprar del catálogo.
5. Reemplazá el arreglo dinámico de `Inventario` por una lista enlazada, manteniendo
   la misma interfaz pública. Si el resto del código sigue compilando sin tocarse,
   el encapsulamiento estaba bien hecho.

---

## Notas

- Sin librerías externas, solo la biblioteca estándar.
- Compila limpio con `-Wall -Wextra`.
- Probado con AddressSanitizer y UndefinedBehaviorSanitizer: sin fugas de memoria
  ni comportamiento indefinido en una partida completa.
