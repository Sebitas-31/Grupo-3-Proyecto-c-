# LogiTrack_CPP

Sistema de consola para administrar paquetes y consultar rutas de entrega. El proyecto está desarrollado en C++17 y utiliza estructuras de datos para organizar el inventario y representar las conexiones entre ciudades.

## Funcionalidades

- Administración de paquetes mediante un árbol de inventario.
- Consulta de rutas entre ciudades mediante un grafo.
- Validación de datos ingresados por consola.
- Archivos CSV de ejemplo en `data/` para paquetes y rutas. Los nombres y teléfonos incluidos son ficticios.

## Requisitos

- Un compilador compatible con C++17, como `g++`.
- En Windows, se puede usar MSYS2 MinGW-w64. El proyecto incluye una tarea de compilación de VS Code en `.vscode/tasks.json`.

## Compilar

Desde la carpeta raíz del proyecto:

```powershell
g++ -std=c++17 -Iinclude src/*.cpp -o LogiTrack.exe
```

## Ejecutar

```powershell
.\LogiTrack.exe
```
