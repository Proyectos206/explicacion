#include <iostream> // Libreria para entrada y salida de datos
#include <string>   // Libreria para manejar textos
using namespace std; // Uso del espacio de nombres estandar

// Admin inicial: usuario admin / clave admin123

// 1. CLASE BASE
class Usuario { // Se define la clase Usuario
private: // Atributos privados de Usuario
    string usuario, clave, nombre, rol; // Variables de datos del usuario

public: // Metodos publicos de la clase
    Usuario() {} // Constructor vacio de Usuario
    Usuario(string u, string c, string n, string r) : usuario(u), clave(c), nombre(n), rol(r) {} // Constructor con parametros de Usuario
    ~Usuario() {} // Destructor de Usuario

    string getUsuario() const { return usuario; } // Retorna el usuario
    string getNombre() const { return nombre; }   // Retorna el nombre
    string getRol() const { return rol; }         // Retorna el rol
    bool validarClave(string c) const { return c == clave; } // Valida si la clave coincide
}; // Fin de la clase Usuario

// 2. CLASES HIJAS (Herencia)
class Admin : public Usuario { // Se define la clase Admin heredando de Usuario
public: // Metodos publicos
    Admin(string u, string c, string n) : Usuario(u, c, n, "ADMIN") {} // Constructor de Admin
    ~Admin() {} // Destructor de Admin
}; // Fin de la clase Admin

class Trabajador : public Usuario { // Se define la clase Trabajador heredando de Usuario
public: // Metodos publicos
    Trabajador(string u, string c, string n) : Usuario(u, c, n, "TRABAJADOR") {} // Constructor de Trabajador
    ~Trabajador() {} // Destructor de Trabajador
}; // Fin de la clase Trabajador

class Cliente : public Usuario { // Se define la clase Cliente heredando de Usuario
public: // Metodos publicos
    Cliente(string u, string c, string n) : Usuario(u, c, n, "CLIENTE") {} // Constructor de Cliente
    ~Cliente() {} // Destructor de Cliente
}; // Fin de la clase Cliente

// 3. CLASE CUENTA
class Cuenta { // Se define la clase Cuenta
private: // Atributos y metodos privados
    int numero = 0; // Numero de cuenta
    string titular; // Usuario titular de la cuenta
    int saldo = 0; // Saldo de la cuenta
    int movMontos[50]; // Arreglo para los montos de movimientos
    string movConceptos[50]; // Arreglo para los conceptos de movimientos
    int cantMov = 0; // Contador de movimientos

    void registrar(int monto, string texto) { // Metodo privado para registrar un movimiento
        movMontos[cantMov] = monto; // Guarda el monto
        movConceptos[cantMov] = texto; // Guarda el concepto
        cantMov++; // Incrementa el contador
    } // Fin de registrar

public: // Metodos publicos
    ~Cuenta() {} // Destructor de Cuenta

    void setNumero(int n) { numero = n; } // Asigna el numero de cuenta
    void setTitular(string t) { titular = t; } // Asigna el titular
    int getNumero() const { return numero; } // Retorna el numero de cuenta
    string getTitular() const { return titular; } // Retorna el titular
    int getSaldo() const { return saldo; } // Retorna el saldo

    bool depositar(int monto, string concepto) { // Metodo para depositar dinero
        if (monto <= 0) { cout << "El monto debe ser mayor a cero.\n"; return false; } // Valida monto positivo
        saldo += monto; // Suma el monto al saldo
        registrar(monto, concepto); // Registra el deposito
        return true; // Retorna exito
    } // Fin de depositar

    bool retirar(int monto, string concepto) { // Metodo para retirar dinero
        if (monto <= 0) { cout << "El monto debe ser mayor a cero.\n"; return false; } // Valida monto positivo
        if (monto > saldo) { cout << "Saldo insuficiente, su saldo es: " << saldo << "\n"; return false; } // Valida saldo suficiente
        saldo -= monto; // Resta el monto al saldo
        registrar(-monto, concepto); // Registra el retiro
        return true; // Retorna exito
    } // Fin de retirar

    void imprimirMovimientos() const { // Metodo para mostrar el historial
        if (cantMov == 0) cout << "  Sin movimientos.\n"; // Mensaje si no hay movimientos
        for (int i = 0; i < cantMov; i++) { // Recorre los movimientos
            cout << "  " << i + 1 << ". "; // Imprime el numero de movimiento
            if (movMontos[i] > 0) cout << "+"; // Imprime signo mas si es positivo
            cout << movMontos[i] << "  " << movConceptos[i] << "\n"; // Imprime monto y concepto
        } // Fin del ciclo for
    } // Fin de imprimirMovimientos
}; // Fin de la clase Cuenta

Usuario usuarios[20]; // Arreglo global de usuarios
int cantUsuarios = 0; // Contador global de usuarios

Cuenta cuentas[20]; // Arreglo global de cuentas
int cantCuentas = 0; // Contador global de cuentas

int leerNumero(string mensaje) { // Funcion para leer un numero
    int n; // Variable entera
    cout << mensaje; // Muestra el mensaje
    cin >> n; // Lee el numero
    return n; // Retorna el numero
} // Fin de leerNumero

string leerTexto(string mensaje) { // Funcion para leer un texto
    string s; // Variable de texto
    cout << mensaje; // Muestra el mensaje
    cin >> ws; // Limpia espacios en blanco del buffer
    getline(cin, s); // Lee la linea completa
    return s; // Retorna el texto
} // Fin de leerTexto

int buscarUsuario(string u) { // Funcion para buscar un usuario por nombre
    for (int i = 0; i < cantUsuarios; i++) // Recorre el arreglo de usuarios
        if (usuarios[i].getUsuario() == u) return i; // Retorna la posicion si lo encuentra
    return -1; // Retorna -1 si no existe
} // Fin de buscarUsuario

int buscarCuenta(int num) { // Funcion para buscar una cuenta por numero
    for (int i = 0; i < cantCuentas; i++) // Recorre el arreglo de cuentas
        if (cuentas[i].getNumero() == num) return i; // Retorna la posicion si la encuentra
    return -1; // Retorna -1 si no existe
} // Fin de buscarCuenta

void crearUsuario(string rol) { // Funcion para crear un trabajador o cliente
    string u = leerTexto("Usuario: "); // Pide el usuario
    if (buscarUsuario(u) != -1) { cout << "El usuario ya existe.\n"; return; } // Verifica si ya existe
    string c = leerTexto("Clave: "); // Pide la clave
    string n = leerTexto("Nombre: "); // Pide el nombre

    if (rol == "TRABAJADOR") usuarios[cantUsuarios] = Trabajador(u, c, n); // Crea objeto Trabajador
    else if (rol == "CLIENTE") usuarios[cantUsuarios] = Cliente(u, c, n); // Crea objeto Cliente
    
    cantUsuarios++; // Aumenta el contador de usuarios
    cout << rol << " creado.\n"; // Confirma la creacion
} // Fin de crearUsuario

void listarUsuarios(string rol) { // Funcion para listar usuarios segun su rol
    for (int i = 0; i < cantUsuarios; i++) // Recorre los usuarios
        if (usuarios[i].getRol() == rol) // Filtra por el rol indicado
            cout << "  " << usuarios[i].getUsuario() << " - " << usuarios[i].getNombre() << "\n"; // Imprime usuario y nombre
} // Fin de listarUsuarios

void menuAdmin() { // Funcion del menu administrador
    int op; // Variable para la opcion
    do { // Inicio del ciclo do-while
        cout << "\n--- ADMINISTRADOR ---\n1. Crear trabajador\n2. Listar trabajadores\n0. Cerrar sesion\n"; // Muestra opciones
        op = leerNumero("Opcion: "); // Lee la opcion
        if (op == 1) crearUsuario("TRABAJADOR"); // Opcion crear trabajador
        else if (op == 2) listarUsuarios("TRABAJADOR"); // Opcion listar trabajadores
    } while (op != 0); // Repite mientras no sea 0
} // Fin de menuAdmin

void menuTrabajador() { // Funcion del menu trabajador
    int op; // Variable para la opcion
    do { // Inicio del ciclo do-while
        cout << "\n--- TRABAJADOR ---\n1. Crear cliente\n2. Abrir cuenta a un cliente\n" // Muestra opciones 1 y 2
             << "3. Depositar en una cuenta\n4. Listar cuentas\n0. Cerrar sesion\n"; // Muestra opciones 3, 4 y 0
        op = leerNumero("Opcion: "); // Lee la opcion
        if (op == 1) { // Si elige 1
            crearUsuario("CLIENTE"); // Llama a crear cliente
        } else if (op == 2) { // Si elige 2
            string u = leerTexto("Usuario del cliente: "); // Pide el usuario del cliente
            int i = buscarUsuario(u); // Busca al cliente
            if (i == -1 || usuarios[i].getRol() != "CLIENTE") { cout << "Cliente no encontrado.\n"; } // Valida que sea un cliente existente
            else { // Si existe
                int dep = leerNumero("Deposito inicial (0 si no hay): "); // Pide deposito inicial
                cuentas[cantCuentas].setNumero(1 + cantCuentas); // Asigna numero de cuenta empezando desde 1
                cuentas[cantCuentas].setTitular(u); // Asigna titular de la cuenta
                if (dep > 0) cuentas[cantCuentas].depositar(dep, "Deposito inicial"); // Realiza deposito inicial si es mayor a 0
                cout << "Cuenta creada. Numero: " << cuentas[cantCuentas].getNumero() << "\n"; // Muestra numero asignado
                cantCuentas++; // Incrementa contador de cuentas
            } // Fin del else
        } else if (op == 3) { // Si elige 3
            int i = buscarCuenta(leerNumero("Numero de cuenta: ")); // Busca la cuenta ingresada
            int monto = leerNumero("Monto a depositar: "); // Pide el monto
            if (i == -1) cout << "Cuenta no encontrada.\n"; // Valida si existe la cuenta
            else if (cuentas[i].depositar(monto, "Deposito en ventanilla")) cout << "Deposito exitoso.\n"; // Deposita el monto
        } else if (op == 4) { // Si elige 4
            for (int i = 0; i < cantCuentas; i++) // Recorre todas las cuentas
                cout << "  Cuenta " << cuentas[i].getNumero() << " | " << cuentas[i].getTitular() // Imprime numero y titular
                     << " | Saldo: " << cuentas[i].getSaldo() << "\n"; // Imprime saldo
        } // Fin del if-else
    } while (op != 0); // Repite mientras no sea 0
} // Fin de menuTrabajador

void menuCliente(string usuario) { // Funcion del menu cliente
    int op; // Variable para la opcion
    do { // Inicio del ciclo do-while
