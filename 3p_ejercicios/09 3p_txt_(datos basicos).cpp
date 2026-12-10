#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class ArchivoDatos {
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
        ofstream archivo("datos.txt");

        if (archivo.is_open()) {
            archivo << nombre << endl;
            archivo << edad << endl;
            archivo << estatura << endl;
            archivo << promedio << endl;
            archivo << inicial << endl;

            archivo.close();

            cout << "\nDatos guardados correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("datos.txt");

        if (archivo.is_open()) {
            getline(archivo, nombre);
            archivo >> edad;
            archivo >> estatura;
            archivo >> promedio;
            archivo >> inicial;

            cout << "\n--- DATOS DEL ARCHIVO ---\n";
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
    ArchivoDatos persona;

    persona.capturar();
    persona.escribir();
    persona.leer();

    return 0;
}
