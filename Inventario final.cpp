#include <iostream>
#include <string>

using namespace std;

struct Producto {
    string codigo;
    string nombre;
    int cantidad;
    double precio;
};

void mostrarMenu();
void pausar();
int buscarProductoPorCodigo(const Producto inventario[], int totalProductos, const string& codigo);
void agregarProducto(Producto inventario[], int& totalProductos, int maxProductos);
void actualizarCantidad(Producto inventario[], int totalProductos);
void generarReporteBajoInventario(const Producto inventario[], int totalProductos);
void listarInventario(const Producto inventario[], int totalProductos);
void simularVenta(Producto inventario[], int totalProductos); 

int main() {
    const int MAX_PRODUCTOS = 100;
    Producto inventario[MAX_PRODUCTOS];
    int totalProductos = 0;
    int opcion;

    cout << "Sistema de inventario \n" << endl;

    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cout << "Por favor, ingrese un numero valido.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            pausar();
            continue;
        }
        cin.ignore();  

        switch (opcion) {
            case 1:
                agregarProducto(inventario, totalProductos, MAX_PRODUCTOS);
                break;
            case 2:
                actualizarCantidad(inventario, totalProductos);
                break;
            case 3:
                generarReporteBajoInventario(inventario, totalProductos);
                break;
            case 4:
                listarInventario(inventario, totalProductos);
                break;
            case 5:
                simularVenta(inventario, totalProductos);
                break;
            case 6:
                cout << "\n¡Gracias por usar el sistema de inventario de GadgetXpress!\n";
                break;
            default:
                cout << "Opcion invalida. Intente nuevamente.\n";
        }

        if (opcion != 6) {
            pausar();
        }

    } while (opcion != 6);

    return 0;
}

void mostrarMenu() {
    cout << "\n     MENU      \n";
    cout << "1. Agregar producto\n";
    cout << "2. Actualizar cantidad\n";
    cout << "3. Reporte de bajo inventario\n";
    cout << "4. Listar inventario completo\n";
    cout << "5. Simular venta de producto\n";
    cout << "6. Salir\n";
    cout << "Seleccione una opcion: ";
}

void pausar() {
    cout << "\nPresione enter para continuar...";
    cin.get();
}

int buscarProductoPorCodigo(const Producto inventario[], int totalProductos, const string& codigo) {
    for (int i = 0; i < totalProductos; i++) {
        if (inventario[i].codigo == codigo) {
            return i; 
        }
    }
    return -1; 
}

void agregarProducto(Producto inventario[], int& totalProductos, int maxProductos) {
    if (totalProductos >= maxProductos) {
        cout << "\nError: El inventario esta lleno. No se pueden agregar mas productos.\n";
        return;
    }

    string codigo;
    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;

    if (buscarProductoPorCodigo(inventario, totalProductos, codigo) != -1) {
        cout << "Error: Ya existe un producto registrado con ese codigo.\n";
        return;
    }

    inventario[totalProductos].codigo = codigo;
    cin.ignore();

    cout << "Ingrese el nombre del producto: ";
    getline(cin, inventario[totalProductos].nombre);

    cout << "Ingrese la cantidad inicial: ";
    cin >> inventario[totalProductos].cantidad;

    cout << "Ingrese el precio: ";
    cin >> inventario[totalProductos].precio;
    cin.ignore();

    totalProductos++;
    cout << "\nProducto agregado con exito.\n";
}

void actualizarCantidad(Producto inventario[], int totalProductos) {
    string codigo;
    cout << "Ingrese el codigo del producto a actualizar: ";
    cin >> codigo;

    int indice = buscarProductoPorCodigo(inventario, totalProductos, codigo);

    if (indice == -1) {
        cout << "Error: El producto no existe en el inventario.\n";
        return;
    }

    cout << "Producto encontrado: " << inventario[indice].nombre << " (Stock actual: " << inventario[indice].cantidad << ")\n";
    cout << "Ingrese la nueva cantidad total en existencia: ";
    cin >> inventario[indice].cantidad;
    cin.ignore();

    cout << "\nCantidad actualizada con exito.\n";
}

void generarReporteBajoInventario(const Producto inventario[], int totalProductos) {
    const int UMBRAL_CRITICO = 5;
    cout << "\n REPORTE DE BAJO INVENTARIO (< " << UMBRAL_CRITICO << " unidades) \n";
    bool hayBajoStock = false;

    for (int i = 0; i < totalProductos; i++) {
        if (inventario[i].cantidad < UMBRAL_CRITICO) {
            cout << "Codigo: " << inventario[i].codigo 
                 << " | Nombre: " << inventario[i].nombre 
                 << " | Stock: " << inventario[i].cantidad << "\n";
            hayBajoStock = true;
        }
    }

    if (!hayBajoStock) {
        cout << "Todos los productos cuentan con stock suficiente.\n";
    }
}

void listarInventario(const Producto inventario[], int totalProductos) {
    if (totalProductos == 0) {
        cout << "\nEl inventario esta completamente vacio.\n";
        return;
    }

    cout << "\n LISTADO DE INVENTARIO \n";
    for (int i = 0; i < totalProductos; i++) {
        cout << "Codigo: " << inventario[i].codigo 
             << " | Producto: " << inventario[i].nombre 
             << " | Stock: " << inventario[i].cantidad 
             << " | Precio: $" << inventario[i].precio << "\n";
    }
}

void simularVenta(Producto inventario[], int totalProductos) {
    string codigoBuscado;
    int cantidadAVender;

    cout << "\n SIMULACION DE VENTA \n";
    cout << "Ingrese el codigo del producto: ";
    cin >> codigoBuscado;

    int indice = buscarProductoPorCodigo(inventario, totalProductos, codigoBuscado);

    if (indice == -1) {
        cout << "Error: El producto con el codigo '" << codigoBuscado << "' no existe en el inventario.\n";
        return;
    }

    cout << "Producto: " << inventario[indice].nombre << " | Disponibles: " << inventario[indice].cantidad << "\n";
    cout << "Ingrese la cantidad que desea vender: ";
    cin >> cantidadAVender;
    cin.ignore();

    if (cantidadAVender <= 0) {
        cout << "Error: La cantidad a vender debe ser mayor a cero.\n";
        return;
    }
    
    if (cantidadAVender > inventario[indice].cantidad) {
        cout << "Error: No hay suficiente inventario. Solicitado: " << cantidadAVender 
             << " | Disponible: " << inventario[indice].cantidad << ".\n";
        return;
    }

    inventario[indice].cantidad -= cantidadAVender;
    cout << "\n¡Venta realizada con exito!\n";
    cout << "Total a pagar: $" << (cantidadAVender * inventario[indice].precio) << "\n";
    cout << "Stock restante de " << inventario[indice].nombre << ": " << inventario[indice].cantidad << "\n";
}