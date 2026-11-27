// inventario - compatible con Dev-C++
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <limits>
#include <ctime>
#include <fstream>
#include <cstdio>
#include <cstdlib>

using namespace std;

/* -------------------------------
   ESTRUCTURAS BASICAS Y UTILES
   ------------------------------- */

struct Fecha {
    int dia, mes, anio;
    string toString() const {
        char buf[20];
        sprintf(buf, "%02d/%02d/%04d", dia, mes, anio);
        return string(buf);
    }
    bool esMenorOIgual(const Fecha &otra) const {
        if (anio != otra.anio) return anio < otra.anio;
        if (mes != otra.mes) return mes < otra.mes;
        return dia <= otra.dia;
    }
};

Fecha fechaHoy() {
    time_t t = time(NULL);
    tm *lt = localtime(&t);
    Fecha f;
    f.dia = lt->tm_mday;
    f.mes = lt->tm_mon + 1;
    f.anio = lt->tm_year + 1900;
    return f;
}

int leerEntero() {
    int valor;
    while (!(cin >> valor)) {
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        cout << "Entrada invalida. Ingrese un numero: ";
    }
    return valor;
}

void limpiarBufferLinea() {
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

union ContactoUnion {
    long telefono;
    char email[64];
    ContactoUnion() { telefono = 0; email[0] = '\0'; }
};

enum Rol { ADMIN = 1, CAJERO = 2, BODEGUERO = 3 };

/* -------------------------------
   ENTIDADES
   ------------------------------- */

struct Producto {
    int codigo;
    string nombre;
    float precio;
    int stock;
    int stockMinimo;
    Fecha caducidad;
    int proveedorId;
};

struct Proveedor {
    int id;
    string nombre;
    string empresa;
    string direccion;
    int telefono;
};

struct Nodo {
    Producto producto;
    Nodo* siguiente;
    Nodo(const Producto &p) : producto(p), siguiente(NULL) {}
};

struct NodoProv {
    Proveedor prov;
    NodoProv* ant;
    NodoProv* sig;
    NodoProv(const Proveedor &p) : prov(p), ant(NULL), sig(NULL) {}
};

/* -------------------------------
   ESTRUCTURAS GLOBALES
   ------------------------------- */

const int MAX = 200;
Producto productosArray[MAX];
int totalArray = 0;

Nodo* inicio = NULL;

NodoProv* headProv = NULL;
NodoProv* tailProv = NULL;
int siguienteProveedorId = 1;

map<int, int> hashProductoIndice;

struct Venta {
    int codigo;
    string nombre;
    int cantidad;
    float total;
    Fecha fecha;
};
struct NodoVenta {
    Venta venta;
    NodoVenta* siguiente;
    NodoVenta(const Venta &v) : venta(v), siguiente(NULL) {}
};
NodoVenta* tope = NULL;

struct Cliente {
    string nombre;
    int prioridad;
};
struct NodoCliente {
    Cliente cliente;
    NodoCliente* siguiente;
    NodoCliente(const Cliente &c) : cliente(c), siguiente(NULL) {}
};
NodoCliente* frente = NULL;
NodoCliente* fin = NULL;
NodoCliente* frentePrioridad = NULL;
NodoCliente* finPrioridad = NULL;

struct NodoABB {
    Producto producto;
    NodoABB* izquierda;
    NodoABB* derecha;
    NodoABB(const Producto &p) : producto(p), izquierda(NULL), derecha(NULL) {}
};
NodoABB* raiz = NULL;

const int INF = (numeric_limits<int>::max)();

class GrafoMat {
public:
    vector<string> sucursales;
    vector<vector<int> > matriz;

    void agregarSucursal(const string &nombre) {
        sucursales.push_back(nombre);
        int n = (int)sucursales.size();
        matriz.resize(n);
        for (int i = 0; i < n; ++i) {
            matriz[i].resize(n, INF);
            matriz[i][i] = 0;
        }
        cout << "Sucursal agregada: " << nombre << "\n";
    }

    void agregarRuta(int origen, int destino, int distancia) {
        int n = (int)sucursales.size();
        if (origen >= 0 && destino >= 0 && origen < n && destino < n) {
            matriz[origen][destino] = distancia;
            matriz[destino][origen] = distancia;
            cout << "Ruta agregada entre " << sucursales[origen]
                 << " y " << sucursales[destino] << " (" << distancia << ")\n";
        } else {
            cout << "Indices invalidos.\n";
        }
    }

    void mostrar() {
        cout << "--- Matriz de Rutas ---\n";
        cout << "    ";
        for (size_t i = 0; i < sucursales.size(); ++i) {
            const string &s = sucursales[i];
            cout << s.substr(0, min(3, (int)s.size())) << "   ";
        }
        cout << "\n";
        for (size_t i = 0; i < matriz.size(); ++i) {
            cout << sucursales[i].substr(0, min(3, (int)sucursales[i].size())) << " ";
            for (size_t j = 0; j < matriz[i].size(); ++j) {
                if (matriz[i][j] == INF) cout << "INF  ";
                else cout << matriz[i][j] << "   ";
            }
            cout << "\n";
        }
    }
} grafoMat;

struct Arista {
    int to;
    int peso;
};

class GrafoDirPesado {
public:
    vector<string> nodos;
    vector<vector<Arista> > ladj;

    int agregarNodo(const string &nombre) {
        nodos.push_back(nombre);
        ladj.push_back(vector<Arista>());
        return (int)nodos.size() - 1;
    }

    void agregarArista(int u, int v, int peso) {
        int n = (int)nodos.size();
        if (u >= 0 && u < n && v >= 0 && v < n) {
            Arista a;
            a.to = v;
            a.peso = peso;
            ladj[u].push_back(a);
        } else {
            cout << "Indices invalidos.\n";
        }
    }

    void mostrar() {
        cout << "--- Grafo Dirigido con peso ---\n";
        for (size_t i = 0; i < nodos.size(); ++i) {
            cout << i << ":" << nodos[i] << " -> ";
            for (size_t j = 0; j < ladj[i].size(); ++j) {
                cout << "(" << ladj[i][j].to << "," << ladj[i][j].peso << ") ";
            }
            cout << "\n";
        }
    }
} grafoDir;

/* -------------------------------
   AUXILIARES DE INVENTARIO Y PEDIDOS
   ------------------------------- */

void reconstruirHashProductos() {
    hashProductoIndice.clear();
    for (int i = 0; i < totalArray; ++i) {
        hashProductoIndice[productosArray[i].codigo] = i;
    }
}

string obtenerNombreProveedor(int proveedorId) {
    NodoProv* tp = headProv;
    while (tp) {
        if (tp->prov.id == proveedorId) return tp->prov.nombre;
        tp = tp->sig;
    }
    return "ProveedorDesconocido";
}

void registrarPedidoStockMinimo(const Producto &p) {
    if (p.stock <= p.stockMinimo) {
        ofstream fout("pedidos.txt", ios::app);
        if (fout) {
            Fecha hoy = fechaHoy();
            string nombreProv = obtenerNombreProveedor(p.proveedorId);
            fout << "Empresa: MiEmpresa S.A. | Fecha: " << hoy.toString()
                 << " | Producto: " << p.nombre
                 << " | Cantidad: " << (p.stockMinimo * 2)
                 << " | Proveedor: " << nombreProv << "\n";
            fout.close();
        }
    }
}

/* -------------------------------
   FUNCIONES DE PRODUCTOS
   ------------------------------- */

void agregarProductoLista() {
    if (totalArray >= MAX) {
        cout << "Inventario lleno.\n";
        return;
    }
    Producto p;
    cout << "Ingrese codigo: ";
    p.codigo = leerEntero();
    limpiarBufferLinea();
    cout << "Nombre: ";
    getline(cin, p.nombre);
    cout << "Precio: ";
    cin >> p.precio;
    cout << "Stock: ";
    p.stock = leerEntero();
    cout << "Stock minimo: ";
    p.stockMinimo = leerEntero();
    cout << "Caducidad (dd mm aaaa): ";
    p.caducidad.dia = leerEntero();
    p.caducidad.mes = leerEntero();
    p.caducidad.anio = leerEntero();
    cout << "Proveedor Id (0 si no asigna): ";
    p.proveedorId = leerEntero();
    limpiarBufferLinea();

    productosArray[totalArray] = p;
    hashProductoIndice[p.codigo] = totalArray;
    totalArray++;

    Nodo* nuevo = new Nodo(p);
    if (inicio == NULL) {
        inicio = nuevo;
    } else {
        Nodo* temp = inicio;
        while (temp->siguiente != NULL) temp = temp->siguiente;
        temp->siguiente = nuevo;
    }

    registrarPedidoStockMinimo(p);
    cout << "Producto agregado.\n";
}

void mostrarListaProductos() {
    cout << "--- Inventario (Lista Enlazada) ---\n";
    Nodo* temp = inicio;
    while (temp != NULL) {
        cout << "Codigo: " << temp->producto.codigo
             << " | " << temp->producto.nombre
             << " | $" << temp->producto.precio
             << " | Stock: " << temp->producto.stock
             << " | Cad: " << temp->producto.caducidad.toString()
             << " | ProvId: " << temp->producto.proveedorId << "\n";
        temp = temp->siguiente;
    }
}

void mostrarProductosArray() {
    cout << "--- Productos (Array) ---\n";
    for (int i = 0; i < totalArray; ++i) {
        const Producto &p = productosArray[i];
        cout << "[" << i << "] " << p.codigo << " | " << p.nombre
             << " | $" << p.precio << " | stock: " << p.stock
             << " | cad: " << p.caducidad.toString()
             << " | provId:" << p.proveedorId << "\n";
    }
}

/* -------------------------------
   PROVEEDORES (lista doble)
   ------------------------------- */

void agregarProveedor() {
    Proveedor pr;
    pr.id = siguienteProveedorId++;
    limpiarBufferLinea();
    cout << "Nombre proveedor: ";
    getline(cin, pr.nombre);
    cout << "Empresa: ";
    getline(cin, pr.empresa);
    cout << "Direccion: ";
    getline(cin, pr.direccion);
    cout << "Telefono: ";
    pr.telefono = leerEntero();

    NodoProv* n = new NodoProv(pr);
    if (!headProv) {
        headProv = tailProv = n;
    } else {
        tailProv->sig = n;
        n->ant = tailProv;
        tailProv = n;
    }
    cout << "Proveedor agregado: id=" << pr.id << "\n";
}

void mostrarProveedores() {
    cout << "--- Proveedores (lista doble) ---\n";
    NodoProv* t = headProv;
    while (t) {
        cout << "[" << t->prov.id << "] " << t->prov.nombre
             << " - " << t->prov.empresa << " Tel: " << t->prov.telefono << "\n";
        t = t->sig;
    }
}

/* -------------------------------
   VENTAS (pila) y reglas de negocio
   ------------------------------- */

double caja = 0.0;

bool productoCaducado(const Producto &p) {
    Fecha hoy = fechaHoy();
    return p.caducidad.esMenorOIgual(hoy);
}

int buscarIndicePorCodigoEnArray(int codigo) {
    map<int, int>::iterator it = hashProductoIndice.find(codigo);
    if (it == hashProductoIndice.end()) return -1;
    return it->second;
}

void registrarVenta() {
    Venta v;
    cout << "Codigo producto: ";
    v.codigo = leerEntero();
    int idx = buscarIndicePorCodigoEnArray(v.codigo);
    if (idx == -1) {
        cout << "Producto no existe.\n";
        return;
    }
    Producto &p = productosArray[idx];

    if (productoCaducado(p)) {
        cout << "ERROR: producto caducado (" << p.caducidad.toString() << "). No se puede vender.\n";
        return;
    }

    cout << "Cantidad: ";
    v.cantidad = leerEntero();
    if (v.cantidad <= 0) {
        cout << "Cantidad invalida.\n";
        return;
    }
    if (v.cantidad > p.stock) {
        cout << "ERROR: stock insuficiente. Disponible: " << p.stock << "\n";
        return;
    }

    v.nombre = p.nombre;
    v.total = v.cantidad * p.precio;
    v.fecha = fechaHoy();

    p.stock -= v.cantidad;
    caja += v.total;

    NodoVenta* nv = new NodoVenta(v);
    nv->siguiente = tope;
    tope = nv;

    cout << "Venta registrada. Total: $" << v.total << "\n";

    if (p.stock <= p.stockMinimo) {
        registrarPedidoStockMinimo(p);
        cout << "Pedido generado (pedidos.txt) por stock minimo.\n";
    }
}

void mostrarHistorialVentas() {
    cout << "--- Historial ventas (tope->base) ---\n";
    NodoVenta* t = tope;
    while (t) {
        cout << "[" << t->venta.codigo << "] " << t->venta.nombre
             << " x" << t->venta.cantidad << " $" << t->venta.total
             << " Fecha: " << t->venta.fecha.toString() << "\n";
        t = t->siguiente;
    }
}

void deshacerVenta() {
    if (!tope) {
        cout << "No hay ventas para deshacer.\n";
        return;
    }
    NodoVenta* t = tope;
    tope = tope->siguiente;

    int idx = buscarIndicePorCodigoEnArray(t->venta.codigo);
    if (idx != -1) {
        productosArray[idx].stock += t->venta.cantidad;
        caja -= t->venta.total;
        cout << "Venta deshecha: " << t->venta.nombre << " x" << t->venta.cantidad << "\n";
    } else {
        cout << "Venta deshecha, producto ya no existe.\n";
    }
    delete t;
}

/* -------------------------------
   COLAS (clientes)
   ------------------------------- */

void agregarCliente() {
    Cliente c;
    limpiarBufferLinea();
    cout << "Nombre cliente: ";
    getline(cin, c.nombre);
    cout << "Prioridad (1 normal, 2 urgente): ";
    c.prioridad = leerEntero();

    NodoCliente* n = new NodoCliente(c);
    if (c.prioridad == 2) {
        if (!frentePrioridad) frentePrioridad = finPrioridad = n;
        else { finPrioridad->siguiente = n; finPrioridad = n; }
    } else {
        if (!frente) frente = fin = n;
        else { fin->siguiente = n; fin = n; }
    }
    cout << "Cliente agregado.\n";
}

void atenderCliente() {
    NodoCliente* atendido = NULL;
    if (frentePrioridad) {
        atendido = frentePrioridad;
        frentePrioridad = frentePrioridad->siguiente;
        if (!frentePrioridad) finPrioridad = NULL;
    } else if (frente) {
        atendido = frente;
        frente = frente->siguiente;
        if (!frente) fin = NULL;
    }

    if (atendido) {
        cout << "Atendiendo: " << atendido->cliente.nombre
             << " (prioridad " << atendido->cliente.prioridad << ")\n";
        delete atendido;
    } else {
        cout << "No hay clientes.\n";
    }
}

void mostrarColas() {
    cout << "--- Cola prioridad ---\n";
    NodoCliente* t = frentePrioridad;
    while (t) {
        cout << t->cliente.nombre << " (Urgente)\n";
        t = t->siguiente;
    }
    cout << "--- Cola normal ---\n";
    t = frente;
    while (t) {
        cout << t->cliente.nombre << " (Normal)\n";
        t = t->siguiente;
    }
}

/* -------------------------------
   ABB (insertar, inorden, buscar)
   ------------------------------- */

NodoABB* insertarABB(NodoABB* nodo, const Producto &p) {
    if (!nodo) return new NodoABB(p);
    if (p.codigo < nodo->producto.codigo) nodo->izquierda = insertarABB(nodo->izquierda, p);
    else if (p.codigo > nodo->producto.codigo) nodo->derecha = insertarABB(nodo->derecha, p);
    else cout << "Codigo duplicado: " << p.codigo << "\n";
    return nodo;
}

void recorridoInorden(NodoABB* n) {
    if (!n) return;
    recorridoInorden(n->izquierda);
    cout << n->producto.codigo << " | " << n->producto.nombre
         << " | $" << n->producto.precio << " | stock: " << n->producto.stock
         << " | cad:" << n->producto.caducidad.toString() << "\n";
    recorridoInorden(n->derecha);
}

void buscarABB(NodoABB* n, int codigo) {
    if (!n) {
        cout << "No encontrado.\n";
        return;
    }
    if (codigo == n->producto.codigo) {
        cout << "Encontrado: " << n->producto.nombre << " stock:" << n->producto.stock << "\n";
    } else if (codigo < n->producto.codigo) {
        buscarABB(n->izquierda, codigo);
    } else {
        buscarABB(n->derecha, codigo);
    }
}

/* -------------------------------
   ORDENAMIENTOS
   ------------------------------- */

void ordenarBurbujaPorPrecio() {
    for (int i = 0; i < totalArray - 1; ++i) {
        for (int j = 0; j < totalArray - i - 1; ++j) {
            if (productosArray[j].precio > productosArray[j + 1].precio) {
                swap(productosArray[j], productosArray[j + 1]);
            }
        }
    }
    reconstruirHashProductos();
    cout << "Ordenado por precio (Burbuja)\n";
}

void ordenarIntercambioPorNombre() {
    for (int i = 0; i < totalArray - 1; ++i) {
        for (int j = i + 1; j < totalArray; ++j) {
            if (productosArray[i].nombre > productosArray[j].nombre) {
                swap(productosArray[i], productosArray[j]);
            }
        }
    }
    reconstruirHashProductos();
    cout << "Ordenado por nombre (Intercambio)\n";
}

void ordenarSeleccionPorCodigo() {
    for (int i = 0; i < totalArray - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < totalArray; ++j) {
            if (productosArray[j].codigo < productosArray[minIdx].codigo) minIdx = j;
        }
        if (minIdx != i) swap(productosArray[i], productosArray[minIdx]);
    }
    reconstruirHashProductos();
    cout << "Ordenado por codigo (Seleccion)\n";
}

int particionQS(int lo, int hi) {
    int pivot = productosArray[hi].stock;
    int i = lo - 1;
    for (int j = lo; j < hi; ++j) {
        if (productosArray[j].stock < pivot) {
            ++i;
            swap(productosArray[i], productosArray[j]);
        }
    }
    swap(productosArray[i + 1], productosArray[hi]);
    return i + 1;
}

void quicksortQS(int lo, int hi) {
    if (lo < hi) {
        int p = particionQS(lo, hi);
        quicksortQS(lo, p - 1);
        quicksortQS(p + 1, hi);
    }
}

void ordenarQuicksortPorStock() {
    if (totalArray > 0) quicksortQS(0, totalArray - 1);
    reconstruirHashProductos();
    cout << "Ordenado por stock (Quicksort)\n";
}

void mergeMS(vector<Producto> &v, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<Producto> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) L[i] = v[l + i];
    for (int j = 0; j < n2; ++j) R[j] = v[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].codigo <= R[j].codigo) v[k++] = L[i++];
        else v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
}

void mergesortCodigo(vector<Producto> &v, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergesortCodigo(v, l, m);
        mergesortCodigo(v, m + 1, r);
        mergeMS(v, l, m, r);
    }
}

/* -------------------------------
   BUSQUEDAS
   ------------------------------- */

int busquedaSecuencialPorNombre(const string &nombre) {
    for (int i = 0; i < totalArray; ++i) {
        if (productosArray[i].nombre == nombre) return i;
    }
    return -1;
}

bool compararPorNombre(const Producto &a, const Producto &b) {
    return a.nombre < b.nombre;
}

int busquedaBinariaPorNombre(vector<Producto> v, const string &nombre) {
    sort(v.begin(), v.end(), compararPorNombre);
    int l = 0, r = (int)v.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (v[m].nombre == nombre) return m;
        if (v[m].nombre < nombre) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int busquedaHashPorCodigo(int codigo) {
    map<int, int>::iterator it = hashProductoIndice.find(codigo);
    if (it == hashProductoIndice.end()) return -1;
    return it->second;
}

/* -------------------------------
   EXPORTAR PEDIDOS A TXT
   ------------------------------- */

void exportarPedidosATxt() {
    ifstream fin("pedidos.txt");
    if (!fin) {
        cout << "No existen pedidos generados.\n";
        return;
    }
    cout << "--- Contenido de pedidos.txt ---\n";
    string linea;
    while (getline(fin, linea)) cout << linea << "\n";
    fin.close();
}

/* -------------------------------
   MENUS
   ------------------------------- */

void menuInventario() {
    int opcion;
    do {
        cout << "\n--- MENU INVENTARIO ---\n";
        cout << "1. Agregar producto (Lista Enlazada)\n";
        cout << "2. Mostrar productos (Lista Enlazada)\n";
        cout << "3. Mostrar productos (Array)\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: agregarProductoLista(); system("pause"); system("cls"); break;
            case 2: mostrarListaProductos(); system("pause"); system("cls"); break;
            case 3: mostrarProductosArray(); system("pause"); system("cls"); break;
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuVentas() {
    int opcion;
    do {
        cout << "\n--- MENU VENTAS ---\n";
        cout << "1. Registrar venta\n";
        cout << "2. Mostrar historial de ventas\n";
        cout << "3. Deshacer ultima venta\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: registrarVenta(); system("pause"); system("cls"); break;
            case 2: mostrarHistorialVentas(); system("pause"); system("cls"); break;
            case 3: deshacerVenta(); system("pause"); system("cls"); break;
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuClientes() {
    int opcion;
    do {
        cout << "\n--- MENU CLIENTES ---\n";
        cout << "1. Agregar cliente\n";
        cout << "2. Atender cliente\n";
        cout << "3. Mostrar colas\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: agregarCliente(); system("pause"); system("cls"); break;
            case 2: atenderCliente(); system("pause"); system("cls"); break;
            case 3: mostrarColas(); system("pause"); system("cls"); break;
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuOrdenamientos() {
    int opcion;
    do {
        cout << "\n--- MENU ORDENAMIENTOS ---\n";
        cout << "1. Burbuja por precio\n";
        cout << "2. Intercambio por nombre\n";
        cout << "3. Seleccion por codigo\n";
        cout << "4. Quicksort por stock\n";
        cout << "5. Mergesort por codigo (usa vector)\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: ordenarBurbujaPorPrecio(); system("pause"); system("cls"); break;
            case 2: ordenarIntercambioPorNombre(); system("pause"); system("cls"); break;
            case 3: ordenarSeleccionPorCodigo(); system("pause"); system("cls"); break;
            case 4: ordenarQuicksortPorStock(); system("pause"); system("cls"); break;
            case 5: {
                vector<Producto> v;
                for (int i = 0; i < totalArray; ++i) v.push_back(productosArray[i]);
                if (!v.empty()) {
                    mergesortCodigo(v, 0, (int)v.size() - 1);
                    cout << "Resultado mergesort por codigo:\n";
                    for (size_t i = 0; i < v.size(); ++i) {
                        cout << v[i].codigo << " " << v[i].nombre << "\n";
                    }
                } else {
                    cout << "No hay productos para ordenar.\n";
                }
                system("pause"); system("cls");
                break;
            }
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuBusquedas() {
    int opcion;
    do {
        cout << "\n--- MENU BUSQUEDAS ---\n";
        cout << "1. Busqueda secuencial por nombre\n";
        cout << "2. Busqueda binaria por nombre (usa copia ordenada)\n";
        cout << "3. Busqueda hash por codigo\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: {
                string nombre;
                limpiarBufferLinea();
                cout << "Nombre a buscar: ";
                getline(cin, nombre);
                int idx = busquedaSecuencialPorNombre(nombre);
                if (idx != -1) cout << "Encontrado: " << productosArray[idx].nombre << " codigo: " << productosArray[idx].codigo << "\n";
                else cout << "No encontrado.\n";
                system("pause"); system("cls");
                break;
            }
            case 2: {
                string nombre;
                limpiarBufferLinea();
                cout << "Nombre a buscar: ";
                getline(cin, nombre);
                vector<Producto> v;
                for (int i = 0; i < totalArray; ++i) v.push_back(productosArray[i]);
                int pos = busquedaBinariaPorNombre(v, nombre);
                if (pos != -1) cout << "Encontrado: " << v[pos].nombre << "\n";
                else cout << "No encontrado.\n";
                system("pause"); system("cls");
                break;
            }
            case 3: {
                cout << "Codigo: ";
                int codigo = leerEntero();
                int idx = busquedaHashPorCodigo(codigo);
                if (idx != -1) cout << "Encontrado: " << productosArray[idx].nombre << "\n";
                else cout << "No encontrado.\n";
                system("pause"); system("cls");
                break;
            }
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuABB() {
    int opcion;
    do {
        cout << "\n--- MENU ARBOL BINARIO DE BUSQUEDA ---\n";
        cout << "1. Agregar producto a ABB\n";
        cout << "2. Mostrar (inorden)\n";
        cout << "3. Buscar por codigo\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: {
                Producto p;
                cout << "Codigo: ";
                p.codigo = leerEntero();
                limpiarBufferLinea();
                cout << "Nombre: ";
                getline(cin, p.nombre);
                cout << "Precio: ";
                cin >> p.precio;
                cout << "Stock: ";
                p.stock = leerEntero();
                cout << "Stock minimo: ";
                p.stockMinimo = leerEntero();
                cout << "Caducidad (dd mm aaaa): ";
                p.caducidad.dia = leerEntero();
                p.caducidad.mes = leerEntero();
                p.caducidad.anio = leerEntero();
                cout << "Proveedor id: ";
                p.proveedorId = leerEntero();
                raiz = insertarABB(raiz, p);
                system("pause"); system("cls");
                break;
            }
            case 2: recorridoInorden(raiz); system("pause"); system("cls"); break;
            case 3: {
                cout << "Codigo a buscar: ";
                int codigo = leerEntero();
                buscarABB(raiz, codigo);
                system("pause"); system("cls");
                break;
            }
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuRutas() {
    int opcion;
    do {
        cout << "\n--- MENU RUTAS / GRAFOS ---\n";
        cout << "1. Agregar sucursal (matriz no dirigida)\n";
        cout << "2. Agregar ruta (matriz no dirigida)\n";
        cout << "3. Mostrar grafo (matriz)\n";
        cout << "4. Agregar nodo grafo dirigido (peso)\n";
        cout << "5. Agregar arista dirigida con peso\n";
        cout << "6. Mostrar grafo dirigido\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: {
                string nombre;
                limpiarBufferLinea();
                cout << "Nombre sucursal: ";
                getline(cin, nombre);
                grafoMat.agregarSucursal(nombre);
                system("pause"); system("cls");
                break;
            }
            case 2: {
                cout << "u v distancia: ";
                int u = leerEntero(), v = leerEntero(), d = leerEntero();
                grafoMat.agregarRuta(u, v, d);
                system("pause"); system("cls");
                break;
            }
            case 3: grafoMat.mostrar(); system("pause"); system("cls"); break;
            case 4: {
                string nombre;
                limpiarBufferLinea();
                cout << "Nombre nodo dirigido: ";
                getline(cin, nombre);
                int id = grafoDir.agregarNodo(nombre);
                cout << "Id: " << id << "\n";
                system("pause"); system("cls");
                break;
            }
            case 5: {
                cout << "u v peso: ";
                int u = leerEntero(), v = leerEntero(), p = leerEntero();
                grafoDir.agregarArista(u, v, p);
                system("pause"); system("cls");
                break;
            }
            case 6: grafoDir.mostrar(); system("pause"); system("cls"); break;
            case 0: cout << "Volviendo...\n"; system("pause"); system("cls"); break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

/* -------------------------------
   MENU PRINCIPAL
   ------------------------------- */

int main() {
    srand((unsigned)time(NULL));

    int opcion;
    do {
        cout << "\n=== MENU PRINCIPAL, ABARROTES MARI===\n";
        cout << "1. Inventario\n";
        cout << "2. Ventas\n";
        cout << "3. Clientes\n";
        cout << "4. Ordenamientos\n";
        cout << "5. Busquedas\n";
        cout << "6. Arbol Binario (ABB)\n";
        cout << "7. Proveedores (lista doble)\n";
        cout << "8. Rutas / Grafos\n";
        cout << "9. Exportar / Mostrar Pedidos (pedidos.txt)\n";
        cout << "10. Mostrar caja actual\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
            case 1: menuInventario(); break;
            case 2: menuVentas(); break;
            case 3: menuClientes(); break;
            case 4: menuOrdenamientos(); break;
            case 5: menuBusquedas(); break;
            case 6: menuABB(); break;
            case 7: {
                cout << "1. Agregar proveedor  2. Mostrar proveedores: ";
                int op2 = leerEntero();
                if (op2 == 1) agregarProveedor();
                else mostrarProveedores();
                system("pause"); system("cls");
                break;
            }
            case 8: menuRutas(); break;
            case 9: exportarPedidosATxt(); system("pause"); system("cls"); break;
            case 10: cout << "Caja actual: $" << caja << "\n"; system("pause"); system("cls"); break;
            case 0: cout << "Saliendo...\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}
