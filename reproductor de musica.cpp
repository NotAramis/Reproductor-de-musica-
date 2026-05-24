#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <conio.h>   

using namespace std;

struct Cancion {
    string titulo;
    string artista;
    string duracion;
};

class Reproductor {
private:
    vector<Cancion> listaCanciones;
    size_t indiceActual;

    void limpiarBuffer() const {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    Reproductor() : indiceActual(0) {}

    void agregarCancion() {
        Cancion nuevaCancion;
        limpiarBuffer();

        cout << "\n--- Agregar Cancion ---\n";
        cout << "Nombre de la cancion: ";
        getline(cin, nuevaCancion.titulo);

        cout << "Artista: ";
        getline(cin, nuevaCancion.artista);

        cout << "Duracion: ";
        getline(cin, nuevaCancion.duracion);

        listaCanciones.push_back(nuevaCancion);
        cout << "\n Cancion insertada en la lista circular con exito \n";
    }

    void mostrarLista() const {
        if (listaCanciones.empty()) {
            cout << "\nNo hay ninguna cancion agregada a la lista.\n";
            return;
        }

        cout << "\n--- Lista Completa de Canciones ---\n";
        for (size_t i = 0; i < listaCanciones.size(); ++i) {
            cout << i + 1 << ". " << listaCanciones[i].titulo
                << " - " << listaCanciones[i].artista
                << " [" << listaCanciones[i].duracion << "]\n";
        }
    }

    void modoReproduccion() {
        if (listaCanciones.empty()) {
            cout << "\nNo hay ninguna cancion agregada a la lista.\n";
            return;
        }

        indiceActual = 0;

        const int ESC = 27;
        const int PRE_FLECHA = 224;
        const int FLECHA_DERECHA = 77;
        const int FLECHA_IZQUIERDA = 75;
        int tecla;

        do {
            
            system("cls");
            cout << "===================================================\n";
            cout << "               REPRODUCIENDO PLAYLIST              \n";
            cout << "===================================================\n";
            cout << " Cancion:  " << listaCanciones[indiceActual].titulo << "\n";
            cout << " Artista:  " << listaCanciones[indiceActual].artista << "\n";
            cout << " Duracion: " << listaCanciones[indiceActual].duracion << "\n";
            cout << "---------------------------------------------------\n";
            cout << " [<-] Anterior   |   [->] Siguiente   |   [ESC] Menu\n";
            cout << "===================================================\n";

            tecla = _getch();

            if (tecla == PRE_FLECHA || tecla == 0) {
                tecla = _getch(); 

                if (tecla == FLECHA_DERECHA) {
                    
                    indiceActual = (indiceActual + 1) % listaCanciones.size();
                }
                else if (tecla == FLECHA_IZQUIERDA) {
                    
                    indiceActual = (indiceActual - 1 + listaCanciones.size()) % listaCanciones.size();
                }
            }

        } while (tecla != ESC); 
    }

    void iniciar() {
        int opcion;
        do {
            cout << "\n===================================\n";
            cout << "         REPRODUCTOR MENU          \n";
            cout << "===================================\n";
            cout << "1. Agregar cancion.\n";
            cout << "2. Mostrar lista completa.\n";
            cout << "3. Reproducir playlist.\n";
            cout << "4. Salir.\n";
            cout << "Seleccione una opcion: ";

            if (!(cin >> opcion)) {
                cout << "Por favor, ingrese un numero valido.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (opcion) {
            case 1:
                agregarCancion();
                break;
            case 2:
                mostrarLista();
                break;
            case 3:
                modoReproduccion();
                break;
            case 4:
                cout << "\nSaliendo del programa.\n";
                break;
            default:
                cout << "Opcion invalida. Intente de nuevo.\n";
            }
        } while (opcion != 4);
    }
};

int main() {
    Reproductor miReproductor;
    miReproductor.iniciar();

    return 0;
}