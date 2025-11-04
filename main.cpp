#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <random>
#include <algorithm>
#include "json.hpp"  // Libreria JSON de nlohmann

using json = nlohmann::json;
using namespace std;

// --- Parametros del mundo ---
const int ANCHO = 10;
const int ALTO = 10;
const int CICLOS = 10;

// --- Clase base ---
class Entidad {
public:
    int x, y;
    char tipo;
    bool viva;

    Entidad(int x, int y, char tipo) : x(x), y(y), tipo(tipo), viva(true) {}
    virtual void actuar(vector<vector<char>>& mundo, vector<Entidad*>& entidades) = 0;
    virtual json serializar() const {
        return {{"x", x}, {"y", y}, {"tipo", string(1, tipo)}, {"viva", viva}};
    }
};

// --- Subclases ---
class Raiz : public Entidad {
public:
    Raiz(int x, int y) : Entidad(x, y, 'R') {}
    void actuar(vector<vector<char>>&, vector<Entidad*>&) override {
        // Las raices no hacen nada (por ahora)
    }
};

class Chispa : public Entidad {
public:
    Chispa(int x, int y) : Entidad(x, y, 'C') {}
    void actuar(vector<vector<char>>& mundo, vector<Entidad*>& entidades) override {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<> dist(-1, 1);

        int nx = x + dist(gen);
        int ny = y + dist(gen);

        if (nx >= 0 && nx < ANCHO && ny >= 0 && ny < ALTO) {
            // Si hay una raiz, la destruye
            auto it = find_if(entidades.begin(), entidades.end(), [&](Entidad* e) {
                return e->x == nx && e->y == ny && e->tipo == 'R' && e->viva;
            });
            if (it != entidades.end()) {
                (*it)->viva = false;
            }
            // Se mueve si la casilla esta vacia
            x = nx; y = ny;
        }
    }
};

class Albo : public Entidad {
public:
    Albo(int x, int y) : Entidad(x, y, 'A') {}
    void actuar(vector<vector<char>>&, vector<Entidad*>&) override {
        // Los albos no crean nuevos (solo actuan)
    }
};

// --- Mostrar mundo ---
void mostrarMundo(const vector<vector<char>>& mundo, int ciclo) {
    cout << "Ciclo " << ciclo + 1 << ":\n";
    for (const auto& fila : mundo) {
        for (char c : fila) cout << c << ' ';
        cout << '\n';
    }
    cout << "\n";
}

// --- Guardar estado JSON ---
void guardarMundo(const string& nombre, const vector<Entidad*>& entidades) {
    json j;
    for (auto e : entidades)
        j["entidades"].push_back(e->serializar());

    ofstream archivo(nombre);
    archivo << j.dump(4);
    archivo.close();

    cout << "Mundo guardado en \"" << nombre << "\".\n";
}

// --- Cargar estado JSON ---
vector<Entidad*> cargarMundo(const string& nombre) {
    vector<Entidad*> entidades;
    ifstream archivo(nombre);
    if (!archivo.is_open()) {
        cerr << "No se pudo abrir el archivo.\n";
        return entidades;
    }

    json j;
    archivo >> j;
    archivo.close();

    for (auto& e : j["entidades"]) {
        char tipo = e["tipo"].get<string>()[0];
        int x = e["x"], y = e["y"];
        bool viva = e["viva"];

        Entidad* nueva = nullptr;
        if (tipo == 'R') nueva = new Raiz(x, y);
        else if (tipo == 'C') nueva = new Chispa(x, y);
        else if (tipo == 'A') nueva = new Albo(x, y);
        if (nueva) {
            nueva->viva = viva;
            entidades.push_back(nueva);
        }
    }

    cout << "Mundo cargado desde \"" << nombre << "\".\n";
    return entidades;
}

// --- Ciclo de simulacion ---
void simular(vector<Entidad*>& entidades, int ciclos) {
    vector<vector<char>> mundo(ALTO, vector<char>(ANCHO, '.'));

    for (int ciclo = 0; ciclo < ciclos; ++ciclo) {
        vector<Entidad*> snapshot = entidades;

        // Fase de accion
        for (Entidad* e : snapshot) {
            if (e->viva) e->actuar(mundo, entidades);
        }

        // Eliminar muertas
        auto it = entidades.begin();
        while (it != entidades.end()) {
            if (!(*it)->viva) {
                delete *it;
                it = entidades.erase(it);
            } else ++it;
        }

        // Limpiar tablero
        for (int y = 0; y < ALTO; ++y)
            for (int x = 0; x < ANCHO; ++x)
                mundo[y][x] = '.';

        // Pintar
        for (Entidad* e : entidades)
            if (e->viva)
                mundo[e->y][e->x] = e->tipo;

        mostrarMundo(mundo, ciclo);
    }
}

// --- Generar posiciones unicas ---
pair<int, int> generarPosicionUnica(vector<pair<int, int>>& usadas, mt19937& gen) {
    uniform_int_distribution<> distX(0, ANCHO - 1);
    uniform_int_distribution<> distY(0, ALTO - 1);
    pair<int, int> pos;
    do {
        pos = {distX(gen), distY(gen)};
    } while (find(usadas.begin(), usadas.end(), pos) != usadas.end());
    usadas.push_back(pos);
    return pos;
}

// --- Programa principal ---
int main() {
    vector<Entidad*> entidades;
    string nombreArchivo;
    int opcion;

    cout << "=== Simulador de Ecosistema ===\n";
    cout << "1. Crear nuevo mundo\n";
    cout << "2. Cargar mundo existente\n";
    cout << "Seleccione una opcion: ";
    cin >> opcion;

    static random_device rd;
    static mt19937 gen(rd());

    if (opcion == 1) {
        cout << "Ingrese nombre del archivo para guardar (ej: mundo1.json): ";
        cin >> nombreArchivo;

        vector<pair<int, int>> posicionesUsadas;

        // Generar 2 raices, 2 chispas y 3 albos sin repetir posiciones
        for (int i = 0; i < 2; ++i) {
            auto [x, y] = generarPosicionUnica(posicionesUsadas, gen);
            entidades.push_back(new Raiz(x, y));
        }
        for (int i = 0; i < 2; ++i) {
            auto [x, y] = generarPosicionUnica(posicionesUsadas, gen);
            entidades.push_back(new Chispa(x, y));
        }
        for (int i = 0; i < 3; ++i) {
            auto [x, y] = generarPosicionUnica(posicionesUsadas, gen);
            entidades.push_back(new Albo(x, y));
        }

        simular(entidades, CICLOS);
        guardarMundo(nombreArchivo, entidades);
    }
    else if (opcion == 2) {
        cout << "Ingrese nombre del archivo a cargar: ";
        cin >> nombreArchivo;
        entidades = cargarMundo(nombreArchivo);

        if (!entidades.empty()) {
            simular(entidades, CICLOS);
            guardarMundo(nombreArchivo, entidades);
        }
    }
    else {
        cout << "Opcion no valida.\n";
    }

    // Liberar memoria
    for (auto e : entidades) delete e;
    return 0;
}
