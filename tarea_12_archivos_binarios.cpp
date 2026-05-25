#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
using namespace std;

struct Producto {
    int codigo;
    char nombre[50];
    float precio;
    int stock;
    bool activo;
};

const char* archivo = "productos.dat";


void registrarProducto() {
    Producto p;
    cout << "\n--- REGISTRAR PRODUCTO ---\n";
    cout << "Codigo: "; cin >> p.codigo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    cout << "Nombre: "; cin.getline(p.nombre, 50);
    cout << "Precio: "; cin >> p.precio;
    cout << "Stock: "; cin >> p.stock;
    p.activo = true;

    ofstream file(archivo, ios::out | ios::app | ios::binary);
    if(!file) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    file.write(reinterpret_cast<char*>(&p), sizeof(Producto));
    file.close();
    cout << "Producto registrado correctamente.\n";
}

void listarProductos() {
    ifstream file(archivo, ios::binary);
    if(!file) {
        cout << "No se pudo abrir el archivo.\n";
        return;
    }
    Producto p;
    cout << "\n--- LISTA DE PRODUCTOS ACTIVOS ---\n";
    while(file.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
        if(p.activo) {
            cout << "Codigo: " << p.codigo
                 << " | Nombre: " << p.nombre
                 << " | Precio: " << p.precio
                 << " | Stock: " << p.stock << endl;
        }
    }
    file.close();
}

Producto buscarPorCodigo(int codigo) {
    ifstream file(archivo, ios::binary);
    Producto p;
    while(file.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
        if(p.codigo == codigo && p.activo) {
            file.close();
            return p;
        }
    }
    file.close();
    p.codigo = -1; 
    return p;
}

void buscarPorNombre(const char* nombre) {
    ifstream file(archivo, ios::binary);
    Producto p;
    cout << "\n--- BUSQUEDA POR NOMBRE ---\n";
    while(file.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
        if(strcmp(p.nombre, nombre) == 0 && p.activo) {
            cout << "Codigo: " << p.codigo
                 << " | Nombre: " << p.nombre
                 << " | Precio: " << p.precio
                 << " | Stock: " << p.stock << endl;
        }
    }
    file.close();
}

void modificarPrecio(int codigo, float nuevoPrecio) {
    fstream file(archivo, ios::in | ios::out | ios::binary);
    Producto p;
    while(file.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
        if(p.codigo == codigo && p.activo) {
            p.precio = nuevoPrecio;
            file.seekp((int)file.tellg() - sizeof(Producto));
            file.write(reinterpret_cast<char*>(&p), sizeof(Producto));
            cout << "Precio actualizado.\n";
            break;
        }
    }
    file.close();
}

void actualizarStock(int codigo, int nuevoStock) {
    fstream file(archivo, ios::in | ios::out | ios::binary);
    Producto p;
    while(file.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
        if(p.codigo == codigo && p.activo) {
            p.stock = nuevoStock;
            file.seekp((int)file.tellg() - sizeof(Producto));
            file.write(reinterpret_cast<char*>(&p), sizeof(Producto));
            cout << "Stock actualizado.\n";
            break;
        }
    }
    file.close();
}

void eliminarProducto(int codigo) {
    fstream file(archivo, ios::in | ios::out | ios::binary);
    Producto p;
    while(file.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
        if(p.codigo == codigo && p.activo) {
            p.activo = false;
            file.seekp((int)file.tellg() - sizeof(Producto));
            file.write(reinterpret_cast<char*>(&p), sizeof(Producto));
            cout << "Producto desactivado.\n";
            break;
        }
    }
    file.close();
}


void procesoVenta() {
    int codigo, cantidad;
    cout << "\n--- PROCESO DE VENTA ---\n";
    cout << "Ingrese codigo del producto: ";
    cin >> codigo;

    Producto p = buscarPorCodigo(codigo);
    if(p.codigo == -1) {
        cout << "Producto no encontrado.\n";
        return;
    }

    cout << "Producto: " << p.nombre << " | Precio: " << p.precio << " | Stock: " << p.stock << endl;
    cout << "Cantidad a comprar: ";
    cin >> cantidad;

    if(cantidad > p.stock) {
        cout << "Stock insuficiente.\n";
        return;
    }

    float subtotal = cantidad * p.precio;
    float iva = subtotal * 0.12;
    float total = subtotal + iva;

    cout << "Subtotal: " << subtotal << endl;
    cout << "IVA (12%): " << iva << endl;
    cout << "Total: " << total << endl;

    
    actualizarStock(p.codigo, p.stock - cantidad);
}


void gestionProductos() {
    int opcion;
    do {
        cout << "\n--- GESTION DE PRODUCTOS ---\n";
        cout << "1. Registrar producto\n";
        cout << "2. Listar productos\n";
        cout << "3. Buscar por codigo\n";
        cout << "4. Buscar por nombre\n";
        cout << "5. Modificar precio\n";
        cout << "6. Actualizar stock\n";
        cout << "7. Eliminar producto\n";
        cout << "8. Volver al menu principal\n";
        cout << "Seleccione opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: registrarProducto(); break;
            case 2: listarProductos(); break;
            case 3: {
                int codigo; cout << "Codigo: "; cin >> codigo;
                Producto p = buscarPorCodigo(codigo);
                if(p.codigo != -1)
                    cout << "Encontrado: " << p.nombre << " | Precio: " << p.precio << " | Stock: " << p.stock << endl;
                else cout << "No encontrado.\n";
                break;
            }
            case 4: {
                char nombre[50]; 
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nombre: "; cin.getline(nombre, 50);
                buscarPorNombre(nombre);
                break;
            }
            case 5: {
                int codigo; float precio;
                cout << "Codigo: "; cin >> codigo;
                cout << "Nuevo precio: "; cin >> precio;
                modificarPrecio(codigo, precio);
                break;
            }
            case 6: {
                int codigo, stock;
                cout << "Codigo: "; cin >> codigo;
                cout << "Nuevo stock: "; cin >> stock;
                actualizarStock(codigo, stock);
                break;
            }
            case 7: {
                int codigo;
                cout << "Codigo: "; cin >> codigo;
                eliminarProducto(codigo);
                break;
            }
        }
    } while(opcion != 8);
}


int main() {
    int opcion;
    do {
        cout << "\n--- MENU PRINCIPAL ---\n";
        cout << "1. Gestion de productos\n";
        cout << "2. Proceso de venta\n";
        cout << "3. Salir\n";
        cout << "Seleccione opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: gestionProductos(); break;
            case 2: procesoVenta(); break;
            case 3: cout << "Saliendo...\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while(opcion != 3);

    return 0;
}
