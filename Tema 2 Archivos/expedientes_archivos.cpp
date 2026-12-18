#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <limits>
#include <fstream>
#include <sstream>
using namespace std;

struct Expediente { int numero; string solicitante; string asunto; };

// Lee un entero; repite si se escribe texto
int leerEntero(const string &msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese un numero: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string leerTexto(const string &msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

void mostrar(const Expediente &e) {
    cout << "  Exp. " << e.numero << " | " << e.solicitante
         << " | " << e.asunto << endl;
}

// ---------- ARCHIVOS ----------
const string F_PEND = "pendientes.csv";
const string F_ATEN = "atendidos.csv";

// Las comas separan campos en el CSV, por eso se reemplazan
string sinComas(string s) {
    for (char &c : s) if (c == ',') c = ';';
    return s;
}

void escribir(ofstream &f, const Expediente &e) {
    f << e.numero << ',' << sinComas(e.solicitante) << ','
      << sinComas(e.asunto) << '\n';
}

bool convertir(const string &linea, Expediente &e) {
    stringstream ss(linea);
    string num;
    if (!getline(ss, num, ',') || !getline(ss, e.solicitante, ',')) return false;
    getline(ss, e.asunto);
    stringstream n(num);
    return static_cast<bool>(n >> e.numero);
}

// ofstream sobrescribe: el archivo refleja el estado actual
void guardar(queue<Expediente> q, stack<Expediente> p) {
    ofstream fp(F_PEND), fa(F_ATEN);
    if (!fp || !fa) { cout << "Error al guardar" << endl; return; }
    while (!q.empty()) { escribir(fp, q.front()); q.pop(); }
    stack<Expediente> inv;  // para guardar del mas antiguo al mas nuevo
    while (!p.empty()) { inv.push(p.top()); p.pop(); }
    while (!inv.empty()) { escribir(fa, inv.top()); inv.pop(); }
}

void cargar(queue<Expediente> &q, stack<Expediente> &p, int &correlativo) {
    string linea;
    Expediente e;
    ifstream fp(F_PEND);
    while (getline(fp, linea))
        if (convertir(linea, e)) {
            q.push(e);
            if (e.numero >= correlativo) correlativo = e.numero + 1;
        }
    ifstream fa(F_ATEN);
    while (getline(fa, linea))
        if (convertir(linea, e)) {
            p.push(e);
            if (e.numero >= correlativo) correlativo = e.numero + 1;
        }
}

// ios::app agrega al final: bitacora de todo lo ocurrido
void bitacora(const string &accion, int numero) {
    ofstream f("bitacora.txt", ios::app);
    f << accion << " expediente " << numero << '\n';
}

// COLA (FIFO): el primer expediente que llega se atiende primero
void registrar(queue<Expediente> &pendientes, int &correlativo) {
    Expediente e;
    e.numero = correlativo++;
    e.solicitante = leerTexto("Solicitante: ");
    e.asunto = leerTexto("Asunto: ");
    pendientes.push(e);
    bitacora("REGISTRADO", e.numero);
    cout << "Registrado con el numero " << e.numero << endl;
}

// Sale de la cola y entra a la pila de atendidos
void atender(queue<Expediente> &pendientes, stack<Expediente> &atendidos) {
    if (pendientes.empty()) { cout << "No hay pendientes" << endl; return; }
    Expediente e = pendientes.front();
    pendientes.pop();
    atendidos.push(e);
    bitacora("ATENDIDO", e.numero);
    cout << "Atendido:" << endl;
    mostrar(e);
}

// PILA (LIFO): se deshace la ultima atencion
void deshacer(queue<Expediente> &pendientes, stack<Expediente> &atendidos) {
    if (atendidos.empty()) { cout << "Nada que deshacer" << endl; return; }
    Expediente e = atendidos.top();
    atendidos.pop();
    // El expediente vuelve al FRENTE: se arma una cola nueva
    queue<Expediente> nueva;
    nueva.push(e);
    while (!pendientes.empty()) { nueva.push(pendientes.front()); pendientes.pop(); }
    pendientes = nueva;
    bitacora("DESHECHO", e.numero);
    cout << "Vuelve a pendientes:" << endl;
    mostrar(e);
}

// Se recibe una COPIA: recorrerla no altera la original
void verPendientes(queue<Expediente> q) {
    cout << "Pendientes: " << q.size() << endl;
    while (!q.empty()) { mostrar(q.front()); q.pop(); }
}

void verAtendidos(stack<Expediente> p) {
    cout << "Atendidos (el ultimo primero): " << p.size() << endl;
    while (!p.empty()) { mostrar(p.top()); p.pop(); }
}

// Busqueda secuencial en un archivo
bool buscarEn(const string &archivo, int numero) {
    ifstream f(archivo);
    string linea;
    Expediente e;
    while (getline(f, linea))
        if (convertir(linea, e) && e.numero == numero) { mostrar(e); return true; }
    return false;
}

void buscar() {
    int n = leerEntero("Numero de expediente: ");
    if (buscarEn(F_PEND, n)) cout << "Estado: PENDIENTE" << endl;
    else if (buscarEn(F_ATEN, n)) cout << "Estado: ATENDIDO" << endl;
    else cout << "No existe" << endl;
}

int main() {
    queue<Expediente> pendientes;
    stack<Expediente> atendidos;
    int correlativo = 1, op;
    cargar(pendientes, atendidos, correlativo);  // recupera lo guardado
    do {
        cout << "\n=== EXPEDIENTES ADMINISTRATIVOS ===\n"
             << "1. Registrar\n2. Atender siguiente\n3. Deshacer atencion\n"
             << "4. Ver pendientes\n5. Ver atendidos\n6. Buscar en archivo\n0. Salir\n";
        op = leerEntero("Opcion: ");
        switch (op) {
            case 1: registrar(pendientes, correlativo); break;
            case 2: atender(pendientes, atendidos); break;
            case 3: deshacer(pendientes, atendidos); break;
            case 4: verPendientes(pendientes); break;
            case 5: verAtendidos(atendidos); break;
            case 6: buscar(); break;
            case 0: cout << "Fin" << endl; break;
            default: cout << "Opcion no valida" << endl;
        }
        if (op >= 1 && op <= 3) guardar(pendientes, atendidos);
    } while (op != 0);
}
