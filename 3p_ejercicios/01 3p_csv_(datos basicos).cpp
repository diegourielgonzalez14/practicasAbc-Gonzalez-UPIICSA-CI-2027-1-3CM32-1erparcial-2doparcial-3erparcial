
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class ArchivoCSV {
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
        ofstream archivo("persona.csv");

        if (archivo.is_open()) {

            archivo << "Nombre,Edad,Estatura,Promedio,Inicial\n";

            archivo << nombre << ","
                    << edad << ","
                    << estatura << ","
                    << promedio << ","
                    << inicial << "\n";

            archivo.close();

            cout << "\nArchivo CSV creado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("persona.csv");
        string linea;

        if (archivo.is_open()) {

            cout << "\n--- CONTENIDO DEL CSV ---\n";

            while (getline(archivo, linea)) {
                cout << linea << endl;
            }

            archivo.close();
        }
        else {
            cout << "No se pudo abrir el archivo.\n";
        }
    }
};

int main() {

    ArchivoCSV persona;

    persona.capturar();
    persona.escribir();
    persona.leer();

    return 0;
}

