#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// TAD (ADT): Arreglo dinamico de calificaciones
class ArregloCalificaciones {
private:
    float* datos;
    int tam;
    int cap;

    void redimensionar(int nuevaCapacidad) {
        float* nuevoArreglo = new float[nuevaCapacidad];
        for (int i = 0; i < tam; i++) {
            nuevoArreglo[i] = datos[i];
        }
        if (datos != NULL) {
            delete[] datos;
        }
        datos = nuevoArreglo;
        cap = nuevaCapacidad;
    }

public:
    ArregloCalificaciones(int capacidadInicial = 4) {
        tam = 0;
        cap = (capacidadInicial > 0) ? capacidadInicial : 4;
        datos = new float[cap];
    }

    ~ArregloCalificaciones() {
        if (datos != NULL) {
            delete[] datos;
            datos = NULL;
        }
    }

    void limpiar() {
        tam = 0;
    }

    int cantidad() const {
        return tam;
    }

    bool estaVacia() const {
        return tam == 0;
    }

    void agregar(float valor) {
        if (tam == cap) {
            redimensionar(cap * 2);
        }
        datos[tam] = valor;
        tam++;
    }

    float obtener(int indice) const {
        if (indice < 0 || indice >= tam) {
            return 0.0f;
        }
        return datos[indice];
    }
};

class JSONArreglo {
private:
    ArregloCalificaciones calificaciones;

    bool esEspacio(char c) {
        return (c == ' ' || c == '\n' || c == '\r' || c == '\t');
    }

public:
    void capturar() {
        int n;
        cout << "Cantidad de calificaciones: ";
        cin >> n;

        while (n < 1) {
            cout << "Cantidad invalida. Ingresa una cantidad mayor a 0: ";
            cin >> n;
        }

        calificaciones.limpiar();

        for (int i = 0; i < n; i++) {
            float valor;
            cout << "Calificacion " << i + 1 << ": ";
            cin >> valor;
            calificaciones.agregar(valor);
        }
    }

    void escribir() {
        ofstream archivo("calificaciones.json");

        if (archivo.is_open()) {
            int total = calificaciones.cantidad();

            archivo << "{\n";
            archivo << "    \"cantidad\": " << total << ",\n";
            archivo << "    \"calificaciones\": [\n";

            for (int i = 0; i < total; i++) {
                archivo << "        " << calificaciones.obtener(i);
                if (i < total - 1) {
                    archivo << ",";
                }
                archivo << "\n";
            }

            archivo << "    ]\n";
            archivo << "}\n";

            archivo.close();

            cout << "\nArreglo guardado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("calificaciones.json");

        if (archivo.is_open()) {
            string contenido = "";
            string linea;
            while (getline(archivo, linea)) {
                contenido += linea + "\n";
            }
            archivo.close();

            size_t posCant = contenido.find("\"cantidad\"");
            if (posCant == string::npos) {
                cout << "Formato JSON invalido.\n";
                return;
            }

            size_t dosPuntosCant = contenido.find(":", posCant);
            if (dosPuntosCant == string::npos) {
                cout << "Formato JSON invalido.\n";
                return;
            }

            int n = 0;
            size_t idx = dosPuntosCant + 1;
            while (idx < contenido.size() && esEspacio(contenido[idx])) {
                idx++;
            }
            while (idx < contenido.size() && contenido[idx] >= '0' && contenido[idx] <= '9') {
                n = n * 10 + (contenido[idx] - '0');
                idx++;
            }

            if (n < 1) {
                cout << "Cantidad invalida en el JSON.\n";
                return;
            }

            size_t posLista = contenido.find("\"calificaciones\"");
            size_t inicioCorchete = contenido.find("[", posLista);
            size_t finCorchete = contenido.find("]", inicioCorchete);

            if (posLista == string::npos || inicioCorchete == string::npos || finCorchete == string::npos) {
                cout << "Arreglo JSON invalido.\n";
                return;
            }

            string bloqueNumeros = contenido.substr(inicioCorchete + 1, finCorchete - inicioCorchete - 1);
            for (size_t i = 0; i < bloqueNumeros.size(); i++) {
                if (bloqueNumeros[i] == ',') {
                    bloqueNumeros[i] = ' ';
                }
            }

            calificaciones.limpiar();
            size_t cursor = 0;
            cout << "\n--- CALIFICACIONES DEL JSON ---\n";

            for (int i = 0; i < n; i++) {
                while (cursor < bloqueNumeros.size() && esEspacio(bloqueNumeros[cursor])) {
                    cursor++;
                }

                size_t finNum = cursor;
                while (finNum < bloqueNumeros.size() && !esEspacio(bloqueNumeros[finNum])) {
                    finNum++;
                }

                string token = bloqueNumeros.substr(cursor, finNum - cursor);
                float valor = (float)atof(token.c_str());
                calificaciones.agregar(valor);
                cursor = finNum;

                cout << "Calificacion " << i + 1
                     << ": " << valor << endl;
            }
        }
        else {
            cout << "No se pudo abrir el archivo.\n";
        }
    }
};

int main() {
    JSONArreglo grupo;

    grupo.capturar();
    grupo.escribir();
    grupo.leer();

    return 0;
}
