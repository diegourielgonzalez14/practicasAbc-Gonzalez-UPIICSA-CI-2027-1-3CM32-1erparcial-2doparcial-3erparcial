#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

class JSONArreglo {
private:
    int n;
    float* calificaciones;

    bool esEspacio(char c) {
        return (c == ' ' || c == '\n' || c == '\r' || c == '\t');
    }

public:
    JSONArreglo() {
        n = 0;
        calificaciones = NULL;
    }

    ~JSONArreglo() {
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
        ofstream archivo("calificaciones.json");

        if (archivo.is_open()) {
            archivo << "{\n";
            archivo << "    \"cantidad\": " << n << ",\n";
            archivo << "    \"calificaciones\": [\n";

            for (int i = 0; i < n; i++) {
                archivo << "        " << calificaciones[i];
                if (i < n - 1) {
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

            n = 0;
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

            if (calificaciones != NULL) {
                delete[] calificaciones;
            }
            calificaciones = new float[n];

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
                calificaciones[i] = (float)atof(token.c_str());
                cursor = finNum;

                cout << "Calificacion " << i + 1
                     << ": " << calificaciones[i] << endl;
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
