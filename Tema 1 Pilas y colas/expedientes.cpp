#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <limits>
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

// COLA (FIFO): el primer expediente que llega se atiende primero
void registrar(queue<Expediente> &pendientes, int &correlativo) {
    Expediente e;
    e.numero = correlativo++;
    e.solicitante = leerTexto("Solicitante: ");
    e.asunto = leerTexto("Asunto: ");
    pendientes.push(e);
    cout << "Registrado con el numero " << e.numero << endl;
}

// Sale de la cola y entra a la pila de atendidos
void atender(queue<Expediente> &pendientes, stack<Expediente> &atendidos) {
    if (pendientes.empty()) { cout << "No hay pendientes" << endl; return; }
    Expediente e = pendientes.front();
    pendientes.pop();
    atendidos.push(e);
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

int main() {
    queue<Expediente> pendientes;
    stack<Expediente> atendidos;
    int correlativo = 1, op;
    do {
        cout << "\n=== EXPEDIENTES ADMINISTRATIVOS ===\n"
             << "1. Registrar\n2. Atender siguiente\n3. Deshacer atencion\n"
             << "4. Ver pendientes\n5. Ver atendidos\n0. Salir\n";
        op = leerEntero("Opcion: ");
        switch (op) {
            case 1: registrar(pendientes, correlativo); break;
            case 2: atender(pendientes, atendidos); break;
            case 3: deshacer(pendientes, atendidos); break;
            case 4: verPendientes(pendientes); break;
            case 5: verAtendidos(atendidos); break;
            case 0: cout << "Fin" << endl; break;
            default: cout << "Opcion no valida" << endl;
        }
    } while (op != 0);
}
