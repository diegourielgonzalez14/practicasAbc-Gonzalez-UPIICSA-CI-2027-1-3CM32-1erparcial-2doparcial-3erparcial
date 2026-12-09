
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class ArchivoXML {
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
        ofstream archivo("persona.xml");

        if (archivo.is_open()) {

            archivo << "<?xml version=\"1.0\"?>" << endl;
            archivo << "<persona>" << endl;

            archivo << "  <nombre>" << nombre
                    << "</nombre>" << endl;

            archivo << "  <edad>" << edad
                    << "</edad>" << endl;

            archivo << "  <estatura>" << estatura
                    << "</estatura>" << endl;

            archivo << "  <promedio>" << promedio
                    << "</promedio>" << endl;

            archivo << "  <inicial>" << inicial
                    << "</inicial>" << endl;

            archivo << "</persona>" << endl;

            archivo.close();

            cout << "\nArchivo XML creado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("persona.xml");
        string linea;

        if (archivo.is_open()) {

            cout << "\n--- CONTENIDO DEL XML ---\n";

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

    ArchivoXML persona;

    persona.capturar();
    persona.escribir();
    persona.leer();

    return 0;
}
