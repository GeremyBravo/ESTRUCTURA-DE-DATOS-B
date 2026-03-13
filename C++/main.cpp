// programa: gestion de inventario de equipos de laboratorio
// descripcion: compatible con c++98. permite registrar, mostrar, buscar, modificar,
// eliminar y generar reporte de equipos de laboratorio usando vector de estructuras.

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cctype>

using namespace std;

// estructura que representa un equipo de laboratorio
struct equipo {
    int id;
    string nombre;
    string tipo;
    int cantidad;
    string ubicacion;
};

// prototipos de funciones
void registrar(vector<equipo> &inventario);
void mostrarTodos(const vector<equipo> &inventario);
void buscar(const vector<equipo> &inventario);
void modificar(vector<equipo> &inventario);
void eliminar(vector<equipo> &inventario);
void reporte(const vector<equipo> &inventario);
void pausa();

// funcion para convertir una cadena a minusculas (busqueda case insensitive)
string aMinusculas(string s) {
    for (size_t i = 0; i < s.length(); ++i)
        s[i] = tolower(s[i]);
    return s;
}

int main() {
    // vector que almacena todos los equipos
    vector<equipo> inventario;

    // --- datos iniciales (minimo 10 registros) usando push_back de objetos ---
    equipo e1; e1.id = 1; e1.nombre = "microscopio optico"; e1.tipo = "microscopia"; e1.cantidad = 5; e1.ubicacion = "laboratorio a"; inventario.push_back(e1);
    equipo e2; e2.id = 2; e2.nombre = "centrifuga"; e2.tipo = "centrifugacion"; e2.cantidad = 2; e2.ubicacion = "laboratorio b"; inventario.push_back(e2);
    equipo e3; e3.id = 3; e3.nombre = "balanza analitica"; e3.tipo = "medicion"; e3.cantidad = 3; e3.ubicacion = "laboratorio a"; inventario.push_back(e3);
    equipo e4; e4.id = 4; e4.nombre = "espectrofotometro"; e4.tipo = "analisis"; e4.cantidad = 1; e4.ubicacion = "laboratorio c"; inventario.push_back(e4);
    equipo e5; e5.id = 5; e5.nombre = "ph metro"; e5.tipo = "medicion"; e5.cantidad = 4; e5.ubicacion = "laboratorio b"; inventario.push_back(e5);
    equipo e6; e6.id = 6; e6.nombre = "estufa de cultivo"; e6.tipo = "incubacion"; e6.cantidad = 2; e6.ubicacion = "laboratorio c"; inventario.push_back(e6);
    equipo e7; e7.id = 7; e7.nombre = "agitador magnetico"; e7.tipo = "mezcla"; e7.cantidad = 3; e7.ubicacion = "laboratorio a"; inventario.push_back(e7);
    equipo e8; e8.id = 8; e8.nombre = "refrigerador"; e8.tipo = "conservacion"; e8.cantidad = 1; e8.ubicacion = "laboratorio b"; inventario.push_back(e8);
    equipo e9; e9.id = 9; e9.nombre = "autoclave"; e9.tipo = "esterilizacion"; e9.cantidad = 1; e9.ubicacion = "laboratorio c"; inventario.push_back(e9);
    equipo e10; e10.id = 10; e10.nombre = "microscopio binocular"; e10.tipo = "microscopia"; e10.cantidad = 2; e10.ubicacion = "laboratorio a"; inventario.push_back(e10);

    int opcion;
    do {
        // menu principal (sin mayusculas ni tildes)
        cout << "\n--- sistema de gestion de inventario de laboratorio ---\n";
        cout << "1. registrar equipo\n";
        cout << "2. mostrar todos los equipos\n";
        cout << "3. buscar equipo (por nombre o tipo)\n";
        cout << "4. modificar equipo\n";
        cout << "5. eliminar equipo\n";
        cout << "6. generar reporte final\n";
        cout << "7. salir\n";
        cout << "seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: registrar(inventario); break;
            case 2: mostrarTodos(inventario); break;
            case 3: buscar(inventario); break;
            case 4: modificar(inventario); break;
            case 5: eliminar(inventario); break;
            case 6: reporte(inventario); break;
            case 7: cout << "saliendo del sistema...\n"; break;
            default: cout << "opcion no valida. intente de nuevo.\n"; pausa();
        }
    } while (opcion != 7);

    return 0;
}

// funcion para registrar un nuevo equipo
void registrar(vector<equipo> &inventario) {
    equipo e;
    cout << "\n--- registro de nuevo equipo ---\n";
    cout << "id: ";
    cin >> e.id;
    cin.ignore(); // limpiar buffer
    cout << "nombre: ";
    getline(cin, e.nombre);
    cout << "tipo: ";
    getline(cin, e.tipo);
    cout << "cantidad: ";
    cin >> e.cantidad;
    cin.ignore();
    cout << "ubicacion: ";
    getline(cin, e.ubicacion);

    inventario.push_back(e);
    cout << "equipo registrado con exito.\n";
    pausa();
}

// funcion para mostrar todos los equipos
void mostrarTodos(const vector<equipo> &inventario) {
    cout << "\n--- lista completa de equipos ---\n";
    if (inventario.empty()) {
        cout << "no hay equipos registrados.\n";
    } else {
        // cabecera de la tabla
        cout << left << setw(5) << "id" << setw(25) << "nombre" << setw(20) << "tipo"
             << setw(10) << "cantidad" << "ubicacion\n";
        cout << string(70, '-') << endl;
        for (size_t i = 0; i < inventario.size(); ++i) {
            const equipo &e = inventario[i];
            cout << left << setw(5) << e.id << setw(25) << e.nombre << setw(20) << e.tipo
                 << setw(10) << e.cantidad << e.ubicacion << endl;
        }
    }
    pausa();
}

// funcion para buscar equipos por nombre o tipo (coincidencia parcial)
void buscar(const vector<equipo> &inventario) {
    if (inventario.empty()) {
        cout << "no hay equipos para buscar.\n";
        pausa();
        return;
    }

    string criterio;
    cout << "\n--- buscar equipo ---\n";
    cout << "ingrese el nombre o tipo a buscar: ";
    cin.ignore();
    getline(cin, criterio);
    string criterioLower = aMinusculas(criterio);

    bool encontrado = false;
    cout << left << setw(5) << "id" << setw(25) << "nombre" << setw(20) << "tipo"
         << setw(10) << "cantidad" << "ubicacion\n";
    cout << string(70, '-') << endl;

    for (size_t i = 0; i < inventario.size(); ++i) {
        const equipo &e = inventario[i];
        string nombreLower = aMinusculas(e.nombre);
        string tipoLower = aMinusculas(e.tipo);
        if (nombreLower.find(criterioLower) != string::npos ||
            tipoLower.find(criterioLower) != string::npos) {
            cout << left << setw(5) << e.id << setw(25) << e.nombre << setw(20) << e.tipo
                 << setw(10) << e.cantidad << e.ubicacion << endl;
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "no se encontraron equipos con ese criterio.\n";
    }
    pausa();
}

// funcion para modificar un equipo existente
void modificar(vector<equipo> &inventario) {
    if (inventario.empty()) {
        cout << "no hay equipos para modificar.\n";
        pausa();
        return;
    }

    int id;
    cout << "\n--- modificar equipo ---\n";
    cout << "ingrese el id del equipo a modificar: ";
    cin >> id;

    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i].id == id) {
            equipo &e = inventario[i];
            cout << "equipo encontrado. ingrese los nuevos datos (deje en blanco para no cambiar):\n";
            cin.ignore();

            string nuevoNombre;
            cout << "nombre actual: " << e.nombre << "\nnuevo nombre: ";
            getline(cin, nuevoNombre);
            if (!nuevoNombre.empty()) e.nombre = nuevoNombre;

            string nuevoTipo;
            cout << "tipo actual: " << e.tipo << "\nnuevo tipo: ";
            getline(cin, nuevoTipo);
            if (!nuevoTipo.empty()) e.tipo = nuevoTipo;

            string nuevaCantidadStr;
            cout << "cantidad actual: " << e.cantidad << "\nnueva cantidad: ";
            getline(cin, nuevaCantidadStr);
            if (!nuevaCantidadStr.empty()) e.cantidad = atoi(nuevaCantidadStr.c_str());

            string nuevaUbicacion;
            cout << "ubicacion actual: " << e.ubicacion << "\nnueva ubicacion: ";
            getline(cin, nuevaUbicacion);
            if (!nuevaUbicacion.empty()) e.ubicacion = nuevaUbicacion;

            cout << "equipo modificado correctamente.\n";
            pausa();
            return;
        }
    }

    cout << "no se encontro un equipo con id " << id << ".\n";
    pausa();
}

// funcion para eliminar un equipo
void eliminar(vector<equipo> &inventario) {
    if (inventario.empty()) {
        cout << "no hay equipos para eliminar.\n";
        pausa();
        return;
    }

    int id;
    cout << "\n--- eliminar equipo ---\n";
    cout << "ingrese el id del equipo a eliminar: ";
    cin >> id;

    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i].id == id) {
            inventario.erase(inventario.begin() + i);
            cout << "equipo eliminado correctamente.\n";
            pausa();
            return;
        }
    }

    cout << "no se encontro un equipo con id " << id << ".\n";
    pausa();
}

// funcion para generar un reporte final con estadisticas
void reporte(const vector<equipo> &inventario) {
    cout << "\n--- reporte final del inventario ---\n";
    if (inventario.empty()) {
        cout << "no hay equipos registrados.\n";
    } else {
        int totalEquipos = inventario.size();
        int totalCantidad = 0;
        // contar por tipo (solo algunos ejemplos)
        int microscopios = 0, centrifugas = 0, balanzas = 0;

        for (size_t i = 0; i < inventario.size(); ++i) {
            const equipo &e = inventario[i];
            totalCantidad += e.cantidad;
            if (aMinusculas(e.tipo).find("microscopia") != string::npos) microscopios += e.cantidad;
            if (aMinusculas(e.tipo).find("centrifugacion") != string::npos) centrifugas += e.cantidad;
            if (aMinusculas(e.tipo).find("medicion") != string::npos) balanzas += e.cantidad;
        }

        cout << "total de equipos (registros): " << totalEquipos << endl;
        cout << "cantidad total de items: " << totalCantidad << endl;
        cout << "equipos de microscopia: " << microscopios << endl;
        cout << "equipos de centrifugacion: " << centrifugas << endl;
        cout << "equipos de medicion: " << balanzas << endl;
        cout << "\n--- detalle completo ---\n";
        mostrarTodos(inventario);
    }
    pausa();
}

// funcion para pausar la pantalla
void pausa() {
    cout << "\npresione enter para continuar...";
    cin.ignore();
    cin.get();
}
