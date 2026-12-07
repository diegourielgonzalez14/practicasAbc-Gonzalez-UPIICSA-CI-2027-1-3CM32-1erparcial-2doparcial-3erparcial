#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class XMLArreglo {
private:
    int n;
    float* calificaciones;

public:
    XMLArreglo() {
        n = 0;
        calificaciones = NULL;
    }

    ~XMLArreglo() {
        if (calificaciones != NULL) {
            delete[] calificaciones;
            calificaciones = NULL;
        }
    }

    void capturar() {
        cout << "Cantidad de calificaciones: ";
        cin >> n;

        while (n < 1) {
            cout << "Cantidad invalida. Ingresa una cantidad mayor a 0: ";
            cin >> n;
        }

        if (calificaciones != NULL) {
            delete[] calificaciones;
        }

        calificaciones = new float[n];

        for (int i = 0; i < n; i++) {
            cout << "Calificacion " << i + 1 << ": ";
            cin >> calificaciones[i];
        }
    }

    void escribir() {
        ofstream archivo("calificaciones.xml");

        if (archivo.is_open()) {
            archivo << "<?xml version=\"1.0\"?>" << endl;
            archivo << "<calificaciones>" << endl;

            archivo << "  <cantidad>" << n
                    << "</cantidad>" << endl;

            archivo << "  <lista>" << endl;

            for (int i = 0; i < n; i++) {
                archivo << "    <calificacion>"
                        << calificaciones[i]
                        << "</calificacion>" << endl;
            }

            archivo << "  </lista>" << endl;
            archivo << "</calificaciones>" << endl;

            archivo.close();

            cout << "\nXML guardado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("calificaciones.xml");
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
    XMLArreglo grupo;

    grupo.capturar();
    grupo.escribir();
    grupo.leer();

    return 0;
}
