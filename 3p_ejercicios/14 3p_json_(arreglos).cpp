
#include <iostream>
#include <fstream>
#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

class JSONArreglo {
private:
    int n;
    float calificaciones[100];

public:

    void capturar() {

        cout << "Cantidad de calificaciones: ";
        cin >> n;

        while (n < 1 || n > 100) {
            cout << "Cantidad invalida. Ingresa otra: ";
            cin >> n;
        }

        for (int i = 0; i < n; i++) {

            cout << "Calificacion " << i + 1 << ": ";
            cin >> calificaciones[i];
        }
    }

    void escribir() {

        json datos;

        datos["cantidad"] = n;
        datos["calificaciones"] = json::array();

        for (int i = 0; i < n; i++) {

            datos["calificaciones"].push_back(
                calificaciones[i]
            );
        }

        ofstream archivo("calificaciones.json");

        if (archivo.is_open()) {

            archivo << datos.dump(4);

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

            json datos;
            archivo >> datos;

            n = datos["cantidad"];

            cout << "\n--- CALIFICACIONES DEL JSON ---\n";

            for (int i = 0; i < n; i++) {

                calificaciones[i] =
                    datos["calificaciones"][i];

                cout << "Calificacion " << i + 1
                     << ": " << calificaciones[i] << endl;
            }

            archivo.close();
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
