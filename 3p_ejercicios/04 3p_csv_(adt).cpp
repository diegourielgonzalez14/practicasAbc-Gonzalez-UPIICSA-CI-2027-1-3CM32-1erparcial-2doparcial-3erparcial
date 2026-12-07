#include <iostream>
#include <fstream>
#include <string>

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

class CSVArreglo {
private:
    ArregloCalificaciones calificaciones;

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
        ofstream archivo("calificaciones.csv");

        if (archivo.is_open()) {
            archivo << "Numero,Calificacion\n";

            for (int i = 0; i < calificaciones.cantidad(); i++) {
                archivo << i + 1 << ","
                        << calificaciones.obtener(i) << "\n";
            }

            archivo.close();

            cout << "\nArreglo guardado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("calificaciones.csv");
        string encabezado;
        int numero;
        float calificacion;

        if (archivo.is_open()) {
            getline(archivo, encabezado);

            cout << "\n--- CALIFICACIONES DEL CSV ---\n";

            while (archivo >> numero) {
                archivo.ignore();

                if (archivo >> calificacion) {
                    cout << "Calificacion " << numero
                         << ": " << calificacion << endl;
                }
            }

            archivo.close();
        }
        else {
            cout << "No se pudo abrir el archivo.\n";
        }
    }
};

int main() {
    CSVArreglo grupo;

    grupo.capturar();
    grupo.escribir();
    grupo.leer();

    return 0;
}
