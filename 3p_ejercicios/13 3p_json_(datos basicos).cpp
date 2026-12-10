
#include <iostream>
#include <fstream>
#include <string>
#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

class ArchivoJSON {
private:
    string nombre;
    int edad;
    float estatura;
    double promedio;
    char inicial;

public:

    void capturar() {
        cout << "Nombre: ";
        getline(cin, nombre);

        cout << "Edad: ";
        cin >> edad;

        cout << "Estatura: ";
        cin >> estatura;

        cout << "Promedio: ";
        cin >> promedio;

        cout << "Inicial: ";
        cin >> inicial;
    }

    void escribir() {

        json datos;

        datos["nombre"] = nombre;
        datos["edad"] = edad;
        datos["estatura"] = estatura;
        datos["promedio"] = promedio;
        datos["inicial"] = string(1, inicial);

        ofstream archivo("persona.json");

        if (archivo.is_open()) {

            archivo << datos.dump(4);

            archivo.close();

            cout << "\nJSON creado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {

        ifstream archivo("persona.json");

        if (archivo.is_open()) {

            json datos;
            archivo >> datos;

            nombre = datos["nombre"];
            edad = datos["edad"];
            estatura = datos["estatura"];
            promedio = datos["promedio"];
            inicial = datos["inicial"].get<string>()[0];

            cout << "\n--- DATOS DEL JSON ---\n";

            cout << "Nombre: " << nombre << endl;
            cout << "Edad: " << edad << endl;
            cout << "Estatura: " << estatura << endl;
            cout << "Promedio: " << promedio << endl;
            cout << "Inicial: " << inicial << endl;

            archivo.close();
        }
        else {
            cout << "No se pudo abrir el archivo.\n";
        }
    }
};

int main() {

    ArchivoJSON persona;

    persona.capturar();
    persona.escribir();
    persona.leer();

    return 0;
}
