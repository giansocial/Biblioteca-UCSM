// ============================================================================
//                    SISTEMA DE BIBLIOTECA UCSM
//              Lenguajes de Programacion II - UCSM 2024
// ============================================================================
//
// FASE 1: Fundamentos POO
//  - Clases y Objetos (Fecha, Validador, Usuario, Prestamo, etc.)
//  - Encapsulamiento (atributos private/protected, getters/setters)
//  - Abstraccion (clase abstracta MaterialBibliografico)
//  - Constructores, destructores, listas de inicializacion
//  - Miembros estaticos (totalInstancias, siguienteId, totalRegistrados)
//  - Autoreferencia y method chaining (*this en Usuario::set*)
//  - Funciones y clases amigas (friend operator<<)
//  - Sobrecarga de operadores (<<, ==, <, +=, [])
//
// FASE 2: Herencia y Excepciones
//  - Herencia publica (Libro/Revista/Tesis : MaterialBibliografico)
//  - Herencia multiple (MaterialBibliografico : IMostrable, ISerializable, IPrestable)
//  - Herencia de excepciones (8 clases : ExcepcionSistema : std::exception)
//  - Manejo de excepciones (try/throw/catch en todo el sistema)
//  - Principios SOLID (SRP, OCP, LSP, ISP, DIP)
//
// FASE 3: Polimorfismo y Plantillas (temas 3.1 - 3.11)
//  - 3.1  Polimorfismo: metodos virtuales en MaterialBibliografico
//  - 3.2  Clases abstractas: MaterialBibliografico con funciones virtuales puras
//  - 3.3  Interfaces: IMostrable, ISerializable, IPrestable (clases abstractas puras)
//  - 3.4  Funciones virtuales: mostrar(), serializar(), getTipo(), editarCamposEspecificos()
//  - 3.5  Reemplazo: serializar(), getTipo() reemplazan completamente al base
//         Refinamiento: mostrar() llama a mostrarDatosBase() y agrega datos propios
//  - 3.6  Binding estatico: templates resueltos en compilacion (Inventario<T>)
//  - 3.7  Binding dinamico: virtual dispatch en runtime via punteros base
//  - 3.8  Introduccion plantillas: template<typename T> en clase y funciones
//  - 3.9  Programacion generica: Inventario<T> funciona con cualquier tipo
//  - 3.10 Plantillas de funciones: mostrarColeccion<T>, ordenarPor<T,Clave>
//  - 3.11 Plantillas de clases: Inventario<T> con buscar, filtrar, eliminar, ordenar
//
// Otros conceptos:
//  - Smart pointers (std::unique_ptr) - sin new/delete manual
//  - STL: vector, find_if, sort, lambdas, map
//  - Persistencia en archivos CSV con delimitador
//
// ============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <memory>
#include <functional>
#include <stdexcept>
#include <ctime>
#include <iomanip>
#include <limits>
#include <cctype>
#include <map>
#include <cmath>
#include <queue>

#include "httplib.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Prototipo de utilidad
void enviarWhatsAppSimulado(const string& telefono, const string& mensaje);

// ============================================================================
// ============================================================================
// SECCION 3: CLASE FECHA
// ============================================================================
const int    DIAS_PRESTAMO            = 7;
const double MULTA_POR_DIA            = 1.50;
const double MULTA_MAXIMA             = 50.0;
const int    MAX_PRESTAMOS_POR_USUARIO = 3;
const string ARCHIVO_MATERIALES       = "materiales.csv";
const string ARCHIVO_USUARIOS         = "usuarios.csv";
const string ARCHIVO_PRESTAMOS        = "prestamos.csv";
const char   DELIM                    = '|';
const int    ANCHO                    = 62;

const string MESES_VALIDOS[] = {
    "enero","febrero","marzo","abril","mayo","junio",
    "julio","agosto","septiembre","octubre","noviembre","diciembre"
};

const int MAX_RENOVACIONES = 1;
const int DIAS_RENOVACION  = 7;

// ============================================================================
// COLORES ANSI - Paleta institucional UCSM (True Color RGB)
// Fuente: style.cls de la plantilla oficial UCSM
// Compatible con Windows 10+, macOS Terminal, iTerm2, Linux
// ============================================================================
namespace Color {
    const string R       = "\033[0m";
    const string B       = "\033[1m";
    const string DIM     = "\033[2m";
    const string ITALIC  = "\033[3m";
    const string UNDERL  = "\033[4m";

    // --- Paleta UCSM (RGB exactos de style.cls) ---
    const string AZUL    = "\033[38;2;2;112;193m";     // azulmedio RGB(2,112,193)
    const string AZULB   = "\033[38;2;50;140;210m";    // azul claro variante
    const string CYAN    = "\033[38;2;0;173;239m";     // cian RGB(0,173,239)
    const string ORO     = "\033[38;2;255;215;0m";     // amarillooro RGB(255,215,0)
    const string BLANCO  = "\033[97m";
    const string GRIS    = "\033[38;2;118;113;113m";   // grisoscuro RGB(118,113,113)

    // --- Mensajes ---
    const string VERDE   = "\033[38;2;46;204;113m";    // verde moderno
    const string ROJO    = "\033[38;2;211;47;47m";     // rojoclaro RGB(211,47,47)
    const string AMARILLO= "\033[38;2;243;188;100m";   // amarillo2 RGB(243,188,100)
    const string MAGENTA = "\033[38;2;93;196;188m";    // cian2 RGB(93,196,188)

    // --- Fondos UCSM ---
    const string BG_AZUL = "\033[48;2;2;112;193m";
    const string BG_DARK = "\033[48;2;20;25;35m";

    void inicializar() {
        #ifdef _WIN32
            HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD dwMode = 0;
            GetConsoleMode(hOut, &dwMode);
            SetConsoleMode(hOut, dwMode | 0x0004);
        #endif
    }
}

// ============================================================================
// SECCION 1: EXCEPCIONES PERSONALIZADAS
// Demuestra: Herencia (Fase 2), polimorfismo (3.1), funciones virtuales (3.4),
//            reemplazo de tipo() en cada clase derivada (3.5)
// ============================================================================
class ExcepcionSistema : public exception {
protected:
    string mensaje;
public:
    explicit ExcepcionSistema(const string& msg) : mensaje(msg) {}
    const char* what() const noexcept override { return mensaje.c_str(); }
    virtual string tipo() const { return "ERROR"; }
};

class MaterialNoEncontrado : public ExcepcionSistema {
public:
    explicit MaterialNoEncontrado(const string& cod)
        : ExcepcionSistema("Material con codigo '" + cod + "' no encontrado.") {}
    string tipo() const override { return "MATERIAL NO ENCONTRADO"; }
};

class SinStock : public ExcepcionSistema {
public:
    explicit SinStock(const string& cod)
        : ExcepcionSistema("Material '" + cod + "' sin ejemplares disponibles.") {}
    string tipo() const override { return "SIN STOCK"; }
};

class CodigoDuplicado : public ExcepcionSistema {
public:
    explicit CodigoDuplicado(const string& cod)
        : ExcepcionSistema("Ya existe un material con codigo '" + cod + "'.") {}
    string tipo() const override { return "CODIGO DUPLICADO"; }
};

class EntradaInvalida : public ExcepcionSistema {
public:
    explicit EntradaInvalida(const string& det)
        : ExcepcionSistema(det) {}
    string tipo() const override { return "ENTRADA INVALIDA"; }
};

class UsuarioNoEncontrado : public ExcepcionSistema {
public:
    explicit UsuarioNoEncontrado(const string& id)
        : ExcepcionSistema("Usuario '" + id + "' no encontrado.") {}
    string tipo() const override { return "USUARIO NO ENCONTRADO"; }
};

class LimitePrestamos : public ExcepcionSistema {
public:
    explicit LimitePrestamos(const string& dni)
        : ExcepcionSistema("Usuario '" + dni + "' alcanzo el limite de " +
                          to_string(MAX_PRESTAMOS_POR_USUARIO) + " prestamos activos.") {}
    string tipo() const override { return "LIMITE PRESTAMOS"; }
};

class ArchivoError : public ExcepcionSistema {
public:
    explicit ArchivoError(const string& arch)
        : ExcepcionSistema("Error al acceder archivo: " + arch) {}
    string tipo() const override { return "ERROR ARCHIVO"; }
};

// ============================================================================
// SECCION 2: UTILIDADES
// Demuestra: Funciones estaticas, encapsulamiento
// ============================================================================
class Utilidades {
public:
    static string trim(const string& s) {
        size_t ini = s.find_first_not_of(" \t\r\n");
        if (ini == string::npos) return "";
        size_t fin = s.find_last_not_of(" \t\r\n");
        return s.substr(ini, fin - ini + 1);
    }

    static string aMinusculas(const string& s) {
        string r = s;
        transform(r.begin(), r.end(), r.begin(),
            [](unsigned char c){ return tolower(c); });
        return r;
    }

    static vector<string> dividir(const string& linea, char delim) {
        vector<string> campos;
        stringstream ss(linea);
        string campo;
        while (getline(ss, campo, delim)) {
            campos.push_back(campo);
        }
        return campos;
    }

    static string sanitizar(const string& s) {
        string r = s;
        replace(r.begin(), r.end(), DELIM, '-');
        return r;
    }

    static bool esNumerico(const string& s) {
        if (s.empty()) return false;
        for (size_t i = 0; i < s.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
        }
        return true;
    }

    static bool esAlfanumerico(const string& s) {
        if (s.empty()) return false;
        for (char c : s) {
            if (!isalnum(static_cast<unsigned char>(c))) return false;
        }
        return true;
    }

    static bool esAlfabetico(const string& s) {
        if (s.empty()) return false;
        for (char c : s) {
            if (!isalpha(static_cast<unsigned char>(c)) && c != ' ') return false;
        }
        return true;
    }
};

// ============================================================================
// SECCION 3: CLASE FECHA
// Demuestra: Sobrecarga de operadores, friend, encapsulamiento
// ============================================================================
class Fecha {
private:
    int dia, mes, anio;

    bool esBisiesto(int a) const {
        return (a % 4 == 0 && a % 100 != 0) || (a % 400 == 0);
    }

    int diasEnMes(int m, int a) const {
        int d[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        if (m == 2 && esBisiesto(a)) return 29;
        return d[m - 1];
    }

    int aJuliano() const {
        int a = anio, m = mes, d = dia;
        if (m <= 2) { a--; m += 12; }
        int A = a / 100;
        int B = 2 - A + A / 4;
        return (int)(365.25 * (a + 4716)) + (int)(30.6001 * (m + 1)) + d + B - 1524;
    }

    static Fecha desdeJuliano(int jd) {
        int l = jd + 68569;
        int n = 4 * l / 146097;
        l -= (146097 * n + 3) / 4;
        int i = 4000 * (l + 1) / 1461001;
        l -= 1461 * i / 4 - 31;
        int j = 80 * l / 2447;
        int d = l - 2447 * j / 80;
        l = j / 11;
        int m = j + 2 - 12 * l;
        int a = 100 * (n - 49) + i + l;
        return Fecha(d, m, a);
    }

public:
    Fecha() : dia(0), mes(0), anio(0) {}
    Fecha(int d, int m, int a) : dia(d), mes(m), anio(a) {}

    bool esNula() const { return dia == 0 && mes == 0 && anio == 0; }

    bool esValida() const {
        if (anio < 1900 || anio > 2100) return false;
        if (mes < 1 || mes > 12) return false;
        if (dia < 1 || dia > diasEnMes(mes, anio)) return false;
        return true;
    }

    static Fecha hoy() {
        time_t t = time(nullptr);
        struct tm* ahora = localtime(&t);
        return Fecha(ahora->tm_mday, ahora->tm_mon + 1, ahora->tm_year + 1900);
    }

    static Fecha desdeTexto(const string& texto) {
        if (texto.empty()) return Fecha();
        if (texto.length() != 10 || texto[2] != '/' || texto[5] != '/') {
            throw EntradaInvalida("Formato de fecha invalido. Use DD/MM/AAAA.");
        }
        string sd = texto.substr(0,2), sm = texto.substr(3,2), sa = texto.substr(6,4);
        if (!Utilidades::esNumerico(sd) || !Utilidades::esNumerico(sm) || !Utilidades::esNumerico(sa)) {
            throw EntradaInvalida("La fecha debe contener solo numeros y barras.");
        }
        int d = stoi(sd), m = stoi(sm), a = stoi(sa);
        Fecha f(d, m, a);
        if (!f.esValida()) throw EntradaInvalida("Fecha fuera de rango valido.");
        return f;
    }

    string aTexto() const {
        if (esNula()) return "";
        ostringstream os;
        os << setfill('0') << setw(2) << dia << "/"
           << setfill('0') << setw(2) << mes << "/" << anio;
        return os.str();
    }

    Fecha sumarDias(int n) const {
        return desdeJuliano(aJuliano() + n);
    }

    int diasHasta(const Fecha& otra) const {
        return otra.aJuliano() - this->aJuliano();
    }

    int getDia() const { return dia; }
    int getMes() const { return mes; }
    int getAnio() const { return anio; }

    bool operator<(const Fecha& o)  const { return aJuliano() < o.aJuliano(); }
    bool operator>(const Fecha& o)  const { return aJuliano() > o.aJuliano(); }
    bool operator==(const Fecha& o) const { return aJuliano() == o.aJuliano(); }
    bool operator<=(const Fecha& o) const { return aJuliano() <= o.aJuliano(); }
    bool operator>=(const Fecha& o) const { return aJuliano() >= o.aJuliano(); }

    friend ostream& operator<<(ostream& os, const Fecha& f) {
        if (f.esNula()) os << "N/A";
        else os << f.aTexto();
        return os;
    }
};

// ============================================================================
// SECCION 4: VALIDADOR DE ENTRADA
// Demuestra: Metodos estaticos, robustez, encapsulamiento
// ============================================================================
class Validador {
public:
    static int leerEntero(const string& prompt, int minimo, int maximo) {
        while (true) {
            cout << "  " << prompt;
            string entrada;
            getline(cin, entrada);
            if (!cin) { cin.clear(); cout << "\n"; continue; }
            entrada = Utilidades::trim(entrada);
            if (entrada.empty()) {
                cout << "  [!] No puede estar vacio.\n";
                continue;
            }
            bool ok = true;
            size_t ini = (entrada[0] == '-') ? 1 : 0;
            if (ini >= entrada.size()) ok = false;
            for (size_t i = ini; i < entrada.size() && ok; i++) {
                if (!isdigit(static_cast<unsigned char>(entrada[i]))) ok = false;
            }
            if (!ok) {
                cout << "  [!] Ingrese solo numeros enteros.\n";
                continue;
            }
            try {
                long long val = stoll(entrada);
                if (val < minimo || val > maximo) {
                    cout << "  [!] Debe estar entre " << minimo << " y " << maximo << ".\n";
                    continue;
                }
                return static_cast<int>(val);
            } catch (...) {
                cout << "  [!] Numero fuera de rango.\n";
            }
        }
    }

    static double leerDecimal(const string& prompt, double minimo, double maximo) {
        while (true) {
            cout << "  " << prompt;
            string entrada;
            getline(cin, entrada);
            if (!cin) { cin.clear(); cout << "\n"; continue; }
            entrada = Utilidades::trim(entrada);
            if (entrada.empty()) {
                cout << "  [!] No puede estar vacio.\n";
                continue;
            }
            bool ok = true;
            int puntos = 0;
            size_t ini = (entrada[0] == '-') ? 1 : 0;
            if (ini >= entrada.size()) ok = false;
            for (size_t i = ini; i < entrada.size() && ok; i++) {
                if (entrada[i] == '.') { puntos++; if (puntos > 1) ok = false; }
                else if (!isdigit(static_cast<unsigned char>(entrada[i]))) ok = false;
            }
            if (!ok) {
                cout << "  [!] Ingrese un numero decimal valido.\n";
                continue;
            }
            try {
                double val = stod(entrada);
                if (val < minimo || val > maximo) {
                    cout << "  [!] Debe estar entre " << fixed << setprecision(2)
                         << minimo << " y " << maximo << ".\n";
                    continue;
                }
                return val;
            } catch (...) {
                cout << "  [!] Numero invalido.\n";
            }
        }
    }

    static string leerCadena(const string& prompt, int minLen = 1, int maxLen = 100) {
        while (true) {
            cout << "  " << prompt;
            string entrada;
            getline(cin, entrada);
            if (!cin) { cin.clear(); cout << "\n"; continue; }
            entrada = Utilidades::trim(entrada);
            entrada = Utilidades::sanitizar(entrada);
            if ((int)entrada.size() < minLen) {
                cout << "  [!] Minimo " << minLen << " caracter(es).\n";
                continue;
            }
            if ((int)entrada.size() > maxLen) {
                cout << "  [!] Maximo " << maxLen << " caracteres.\n";
                continue;
            }
            return entrada;
        }
    }

    static string leerCadenaAlfabetica(const string& prompt, int minLen = 2, int maxLen = 80) {
        while (true) {
            string s = leerCadena(prompt, minLen, maxLen);
            if (Utilidades::esAlfabetico(s)) return s;
            cout << "  [!] Solo se permiten letras y espacios.\n";
        }
    }

    static string leerCodigo(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt, 3, 15);
            if (Utilidades::esAlfanumerico(s)) return s;
            cout << "  [!] El codigo debe ser alfanumerico (letras y numeros, sin espacios).\n";
        }
    }

    static string leerDNI(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt, 8, 8);
            if (Utilidades::esNumerico(s) && s.size() == 8) return s;
            cout << "  [!] El DNI debe tener exactamente 8 digitos numericos.\n";
        }
    }

    static string leerCodigoEstudiante(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt, 5, 20);
            if (Utilidades::esAlfanumerico(s)) return s;
            cout << "  [!] El codigo estudiantil debe ser alfanumerico.\n";
        }
    }

    static string leerMes(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt, 3, 20);
            string sl = Utilidades::aMinusculas(s);
            for (int i = 0; i < 12; i++) {
                if (MESES_VALIDOS[i] == sl) return MESES_VALIDOS[i];
            }
            cout << "  [!] Mes invalido. Ingrese un mes valido (enero-diciembre).\n";
        }
    }

    static string leerEmail(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt, 5, 80);
            size_t arroba = s.find('@');
            size_t punto = s.rfind('.');
            if (arroba != string::npos && punto != string::npos &&
                arroba > 0 && punto > arroba + 1 && punto < s.size() - 1) {
                return s;
            }
            cout << "  [!] Formato de email invalido (ejemplo: usuario@dominio.com).\n";
        }
    }

    static string leerTelefono(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt, 7, 15);
            if (Utilidades::esNumerico(s)) return s;
            cout << "  [!] El telefono debe contener solo digitos.\n";
        }
    }

    static bool confirmar(const string& prompt) {
        while (true) {
            cout << "  " << prompt << " (S/N): ";
            string entrada;
            getline(cin, entrada);
            if (!cin) { cin.clear(); cout << "\n"; continue; }
            entrada = Utilidades::trim(entrada);
            string el = Utilidades::aMinusculas(entrada);
            if (el == "s" || el == "si") return true;
            if (el == "n" || el == "no") return false;
            cout << "  [!] Responda S o N.\n";
        }
    }

    static Fecha leerFecha(const string& prompt) {
        while (true) {
            string s = leerCadena(prompt + " (DD/MM/AAAA): ", 10, 10);
            try {
                Fecha f = Fecha::desdeTexto(s);
                return f;
            } catch (const EntradaInvalida& e) {
                cout << "  [!] " << e.what() << "\n";
            }
        }
    }

    static string leerCadenaOpcional(const string& prompt, const string& actual) {
        cout << "  " << prompt << " [" << actual << "]: ";
        string entrada;
        getline(cin, entrada);
        if (!cin) { cin.clear(); return actual; }
        entrada = Utilidades::trim(entrada);
        entrada = Utilidades::sanitizar(entrada);
        return entrada.empty() ? actual : entrada;
    }

    static int leerEnteroOpcional(const string& prompt, int actual, int minimo, int maximo) {
        while (true) {
            cout << "  " << prompt << " [" << actual << "]: ";
            string entrada;
            getline(cin, entrada);
            if (!cin) { cin.clear(); return actual; }
            entrada = Utilidades::trim(entrada);
            if (entrada.empty()) return actual;
            bool ok = true;
            for (char c : entrada) {
                if (!isdigit(static_cast<unsigned char>(c))) { ok = false; break; }
            }
            if (!ok) { cout << "  [!] Ingrese un numero valido.\n"; continue; }
            try {
                int val = stoi(entrada);
                if (val < minimo || val > maximo) {
                    cout << "  [!] Debe estar entre " << minimo << " y " << maximo << ".\n";
                    continue;
                }
                return val;
            } catch (...) {
                cout << "  [!] Numero invalido.\n";
            }
        }
    }
};

// ============================================================================
// SECCION 5: INTERFACES (3.3 - Interfaces, 3.2 - Clases Abstractas)
// Demuestra: Interfaces como clases abstractas puras (solo metodos virtuales puros),
//            Principio ISP (Interface Segregation), herencia multiple
// ============================================================================
class IMostrable {
public:
    virtual ~IMostrable() = default;
    virtual void mostrar() const = 0;
};

class ISerializable {
public:
    virtual ~ISerializable() = default;
    virtual string serializar(char delim) const = 0;
};

class IPrestable {
public:
    virtual ~IPrestable() = default;
    virtual void prestar() = 0;
    virtual void devolver() = 0;
    virtual bool estaDisponible() const = 0;
};

// ============================================================================
// SECCION 6: CLASE ABSTRACTA MaterialBibliografico (3.1, 3.2, 3.4, 3.7)
// Demuestra: Clase abstracta (3.2) con funciones virtuales puras (3.4),
//            polimorfismo (3.1), binding dinamico (3.7) via punteros base,
//            herencia multiple de interfaces, encapsulamiento, operadores, friend
// ============================================================================
class MaterialBibliografico : public IMostrable, public ISerializable, public IPrestable {
protected:
    string codigo;
    string titulo;
    int    cantidadTotal;
    int    cantidadDisponible;

    static int totalInstancias;

public:
    MaterialBibliografico(const string& cod, const string& tit, int total, int disp)
        : codigo(cod), titulo(tit), cantidadTotal(total), cantidadDisponible(disp) {
        totalInstancias++;
    }

    virtual ~MaterialBibliografico() { totalInstancias--; }

    MaterialBibliografico(const MaterialBibliografico&) = delete;
    MaterialBibliografico& operator=(const MaterialBibliografico&) = delete;

    // --- Getters (encapsulamiento) ---
    string getCodigo()   const { return codigo; }
    string getTitulo()   const { return titulo; }
    int getCantidadTotal()     const { return cantidadTotal; }
    int getCantidadDisponible() const { return cantidadDisponible; }
    int getCantidadPrestada()   const { return cantidadTotal - cantidadDisponible; }

    // --- Setters con validacion ---
    void setTitulo(const string& t) { titulo = t; }

    void setCantidadTotal(int t) {
        int prestados = cantidadTotal - cantidadDisponible;
        if (t < prestados) {
            throw EntradaInvalida("No se puede reducir a " + to_string(t) +
                                  ". Hay " + to_string(prestados) + " ejemplar(es) prestado(s).");
        }
        cantidadDisponible = t - prestados;
        cantidadTotal = t;
    }

    // --- IPrestable ---
    void prestar() override {
        if (cantidadDisponible <= 0) throw SinStock(codigo);
        cantidadDisponible--;
    }

    void devolver() override {
        if (cantidadDisponible >= cantidadTotal) {
            throw ExcepcionSistema("Todos los ejemplares de '" + codigo + "' ya estan disponibles.");
        }
        cantidadDisponible++;
    }

    bool estaDisponible() const override { return cantidadDisponible > 0; }

    // --- Metodo base para refinamiento (3.5 del silabo) ---
    // Las clases derivadas llaman a este metodo y agregan sus propios datos
    void mostrarDatosBase() const {
        cout << "    " << Color::DIM << "Codigo    : " << Color::R << Color::B << codigo << Color::R << "\n"
             << "    " << Color::DIM << "Titulo    : " << Color::R << titulo << "\n"
             << "    " << Color::DIM << "Disponible: " << Color::R;
        if (cantidadDisponible == 0)
            cout << Color::ROJO << cantidadDisponible << Color::R;
        else if (cantidadDisponible <= 2)
            cout << Color::AMARILLO << cantidadDisponible << Color::R;
        else
            cout << Color::VERDE << cantidadDisponible << Color::R;
        cout << "/" << cantidadTotal << " ejemplares\n";
    }

    // --- Tipo del material (polimorfismo) ---
    virtual string getTipo() const = 0;

    // --- Edicion de campos especificos (polimorfismo) ---
    virtual void editarCamposEspecificos() = 0;

    // --- Sobrecarga de operadores ---
    bool operator==(const MaterialBibliografico& o) const { return codigo == o.codigo; }
    bool operator<(const MaterialBibliografico& o)  const { return codigo < o.codigo; }

    MaterialBibliografico& operator+=(int cantidad) {
        if (cantidad <= 0) throw EntradaInvalida("La cantidad a agregar debe ser positiva.");
        cantidadTotal += cantidad;
        cantidadDisponible += cantidad;
        return *this;
    }

    // --- Friend: sobrecarga de operador de insercion ---
    friend ostream& operator<<(ostream& os, const MaterialBibliografico& m) {
        os << "[" << m.getTipo() << "] " << m.codigo << " - " << m.titulo
           << " (Disp: " << m.cantidadDisponible << "/" << m.cantidadTotal << ")";
        return os;
    }

    // --- Miembro estatico ---
    static int getTotalInstancias() { return totalInstancias; }
};
int MaterialBibliografico::totalInstancias = 0;

// ============================================================================
// SECCION 7: CLASES DERIVADAS (3.1, 3.4, 3.5, 3.7)
// Demuestra: Herencia publica, polimorfismo (3.1), override (3.4),
//            REEMPLAZO (3.5): serializar(), getTipo() reemplazan 100% al base
//            REFINAMIENTO (3.5): mostrar() llama mostrarDatosBase() y agrega datos
//            Binding dinamico (3.7): al llamar via MaterialBibliografico*
// ============================================================================
class Libro : public MaterialBibliografico {
private:
    string autor;
    int    numPaginas;

public:
    Libro(const string& cod, const string& tit, int total, int disp,
          const string& aut, int pags)
        : MaterialBibliografico(cod, tit, total, disp), autor(aut), numPaginas(pags) {}

    string getAutor() const { return autor; }
    int    getNumPaginas() const { return numPaginas; }
    void   setAutor(const string& a) { autor = a; }
    void   setNumPaginas(int p) { numPaginas = p; }

    // Reemplazo (3.5): reemplaza completamente la funcion virtual pura
    string getTipo() const override { return "Libro"; }

    // Refinamiento (3.5): llama al metodo base y extiende con datos especificos
    void mostrar() const override {
        cout << "  " << Color::B << Color::AZULB << "[LIBRO]" << Color::R << "\n";
        mostrarDatosBase();
        cout << "    " << Color::DIM << "Autor     : " << Color::R << autor << "\n"
             << "    " << Color::DIM << "Paginas   : " << Color::R << numPaginas << "\n";
    }

    // Reemplazo (3.5): implementacion completamente nueva, no llama al base
    string serializar(char d) const override {
        return "L" + string(1,d) + codigo + d + titulo + d +
               to_string(cantidadTotal) + d + to_string(cantidadDisponible) + d +
               autor + d + to_string(numPaginas);
    }

    void editarCamposEspecificos() override {
        autor = Validador::leerCadenaOpcional("Autor", autor);
        numPaginas = Validador::leerEnteroOpcional("Paginas", numPaginas, 1, 50000);
    }
};

class Revista : public MaterialBibliografico {
private:
    int    numEdicion;
    string mes;

public:
    Revista(const string& cod, const string& tit, int total, int disp,
            int ed, const string& m)
        : MaterialBibliografico(cod, tit, total, disp), numEdicion(ed), mes(m) {}

    int    getNumEdicion() const { return numEdicion; }
    string getMes() const { return mes; }

    // Reemplazo (3.5)
    string getTipo() const override { return "Revista"; }

    // Refinamiento (3.5): invoca mostrarDatosBase() del padre y agrega sus datos
    void mostrar() const override {
        cout << "  " << Color::B << Color::MAGENTA << "[REVISTA]" << Color::R << "\n";
        mostrarDatosBase();
        cout << "    " << Color::DIM << "Edicion   : " << Color::R << "#" << numEdicion << "\n"
             << "    " << Color::DIM << "Mes       : " << Color::R << mes << "\n";
    }

    // Reemplazo (3.5): implementacion completamente propia
    string serializar(char d) const override {
        return "R" + string(1,d) + codigo + d + titulo + d +
               to_string(cantidadTotal) + d + to_string(cantidadDisponible) + d +
               to_string(numEdicion) + d + mes;
    }

    void editarCamposEspecificos() override {
        numEdicion = Validador::leerEnteroOpcional("Edicion", numEdicion, 1, 99999);
        cout << "  Mes actual: " << mes << "\n";
        string nuevoMes = Validador::leerCadenaOpcional("Mes", mes);
        string ml = Utilidades::aMinusculas(Utilidades::trim(nuevoMes));
        bool valido = false;
        for (int i = 0; i < 12; i++) {
            if (MESES_VALIDOS[i] == ml) { valido = true; mes = ml; break; }
        }
        if (!valido && nuevoMes != mes) {
            cout << "  [!] Mes invalido. Se mantiene el actual.\n";
        }
    }
};

class Tesis : public MaterialBibliografico {
private:
    string autor;
    string carrera;
    int    anioPublicacion;

public:
    Tesis(const string& cod, const string& tit, int total, int disp,
          const string& aut, const string& car, int anio)
        : MaterialBibliografico(cod, tit, total, disp),
          autor(aut), carrera(car), anioPublicacion(anio) {}

    string getAutor()   const { return autor; }
    string getCarrera() const { return carrera; }
    int    getAnio()    const { return anioPublicacion; }

    // Reemplazo (3.5)
    string getTipo() const override { return "Tesis"; }

    // Refinamiento (3.5): invoca mostrarDatosBase() del padre y extiende
    void mostrar() const override {
        cout << "  " << Color::B << Color::CYAN << "[TESIS]" << Color::R << "\n";
        mostrarDatosBase();
        cout << "    " << Color::DIM << "Autor     : " << Color::R << autor << "\n"
             << "    " << Color::DIM << "Carrera   : " << Color::R << carrera << "\n"
             << "    " << Color::DIM << "Anio      : " << Color::R << anioPublicacion << "\n";
    }

    // Reemplazo (3.5): implementacion completamente propia
    string serializar(char d) const override {
        return "T" + string(1,d) + codigo + d + titulo + d +
               to_string(cantidadTotal) + d + to_string(cantidadDisponible) + d +
               autor + d + carrera + d + to_string(anioPublicacion);
    }

    void editarCamposEspecificos() override {
        autor = Validador::leerCadenaOpcional("Autor", autor);
        carrera = Validador::leerCadenaOpcional("Carrera", carrera);
        anioPublicacion = Validador::leerEnteroOpcional("Anio publicacion", anioPublicacion, 1900, 2100);
    }
};

// ============================================================================
// SECCION 8: CLASE USUARIO
// Demuestra: Encapsulamiento, friend, static, method chaining (*this)
// ============================================================================
class Usuario {
private:
    string dni;
    string codigoEstudiante;
    string nombre;
    string email;
    string telefono;
    Fecha  fechaRegistro;
    int    semanasPenalidad;

    static int totalRegistrados;

public:
    Usuario(const string& d, const string& ce, const string& n,
            const string& e, const string& t, const Fecha& fr, int penalidad = 0)
        : dni(d), codigoEstudiante(ce), nombre(n), email(e), telefono(t), fechaRegistro(fr), semanasPenalidad(penalidad) {
        totalRegistrados++;
    }

    Usuario(const string& d, const string& ce, const string& n,
            const string& e, const string& t)
        : dni(d), codigoEstudiante(ce), nombre(n), email(e), telefono(t),
          fechaRegistro(Fecha::hoy()), semanasPenalidad(0) {
        totalRegistrados++;
    }

    // --- Method chaining (interfaz fluida) ---
    Usuario& setNombre(const string& n)   { nombre = n; return *this; }
    Usuario& setEmail(const string& e)    { email = e; return *this; }
    Usuario& setTelefono(const string& t) { telefono = t; return *this; }
    Usuario& setSemanasPenalidad(int s)   { semanasPenalidad = s; return *this; }

    // --- Getters ---
    string getDni()              const { return dni; }
    string getCodigoEstudiante() const { return codigoEstudiante; }
    string getNombre()           const { return nombre; }
    string getEmail()            const { return email; }
    string getTelefono()         const { return telefono; }
    Fecha  getFechaRegistro()    const { return fechaRegistro; }
    int    getSemanasPenalidad() const { return semanasPenalidad; }

    // --- Sobrecarga de operadores ---
    bool operator==(const Usuario& o) const { return dni == o.dni; }
    bool operator<(const Usuario& o)  const { return dni < o.dni; }

    // --- Friend ---
    friend ostream& operator<<(ostream& os, const Usuario& u) {
        os << "DNI: " << u.dni << " | " << u.nombre << " | Cod: " << u.codigoEstudiante;
        return os;
    }

    void mostrar() const {
        cout << "  " << Color::DIM << "DNI           : " << Color::R << Color::B << dni << Color::R << "\n"
             << "  " << Color::DIM << "Cod. Estudiante: " << Color::R << codigoEstudiante << "\n"
             << "  " << Color::DIM << "Nombre        : " << Color::R << nombre << "\n"
             << "  " << Color::DIM << "Email         : " << Color::R << email << "\n"
             << "  " << Color::DIM << "Telefono      : " << Color::R << telefono << "\n"
             << "  " << Color::DIM << "Registrado    : " << Color::R << fechaRegistro << "\n"
             << "  " << Color::DIM << "Penalidad     : " << Color::R << semanasPenalidad << " semanas\n";
    }

    string serializar(char d) const {
        return dni + string(1,d) + codigoEstudiante + d + nombre + d +
               email + d + telefono + d + fechaRegistro.aTexto() + d + to_string(semanasPenalidad);
    }

    static int getTotalRegistrados() { return totalRegistrados; }
};
int Usuario::totalRegistrados = 0;

// ============================================================================
// SECCION 9: CLASE PRESTAMO
// Demuestra: Composicion, miembros estaticos, calculo de penalidades
// ============================================================================
class Prestamo {
private:
    int    id;
    string dniUsuario;
    string codigoMaterial;
    Fecha  fechaPrestamo;
    Fecha  fechaDevEsperada;
    Fecha  fechaDevReal;
    double multa;
    bool   activo;
    int    renovaciones;

    static int siguienteId;

public:
    Prestamo(const string& dni, const string& codMat, int diasPrestamo = DIAS_PRESTAMO)
        : id(siguienteId++), dniUsuario(dni), codigoMaterial(codMat),
          fechaPrestamo(Fecha::hoy()),
          fechaDevEsperada(Fecha::hoy().sumarDias(diasPrestamo)),
          multa(0.0), activo(true), renovaciones(0) {}

    Prestamo(int pid, const string& dni, const string& codMat,
             const Fecha& fp, const Fecha& fde, const Fecha& fdr,
             double m, bool act, int ren = 0)
        : id(pid), dniUsuario(dni), codigoMaterial(codMat),
          fechaPrestamo(fp), fechaDevEsperada(fde), fechaDevReal(fdr),
          multa(m), activo(act), renovaciones(ren) {
        if (pid >= siguienteId) siguienteId = pid + 1;
    }

    void devolver() {
        activo = false;
        fechaDevReal = Fecha::hoy();
        int dias = fechaDevEsperada.diasHasta(fechaDevReal);
        if (dias > 0) {
            multa = min(dias * MULTA_POR_DIA, MULTA_MAXIMA);
        }
    }

    double calcularMultaActual() const {
        if (!activo) return multa;
        int diasRetraso = fechaDevEsperada.diasHasta(Fecha::hoy());
        if (diasRetraso > 0) return min(diasRetraso * MULTA_POR_DIA, MULTA_MAXIMA);
        return 0.0;
    }

    bool estaVencido() const {
        return activo && Fecha::hoy() > fechaDevEsperada;
    }

    int diasRestantes() const {
        if (!activo) return 0;
        return Fecha::hoy().diasHasta(fechaDevEsperada);
    }

    void renovar(int diasExtra) {
        fechaDevEsperada = fechaDevEsperada.sumarDias(diasExtra);
        renovaciones++;
    }

    // --- Getters ---
    int    getId()               const { return id; }
    string getDniUsuario()       const { return dniUsuario; }
    string getCodigoMaterial()   const { return codigoMaterial; }
    Fecha  getFechaPrestamo()    const { return fechaPrestamo; }
    Fecha  getFechaDevEsperada() const { return fechaDevEsperada; }
    Fecha  getFechaDevReal()     const { return fechaDevReal; }
    double getMulta()            const { return multa; }
    bool   estaActivo()          const { return activo; }
    int    getRenovaciones()     const { return renovaciones; }

    void mostrar() const {
        cout << "    " << Color::B << "Prestamo #" << id << Color::R << "\n"
             << "      " << Color::DIM << "Usuario (DNI) : " << Color::R << dniUsuario << "\n"
             << "      " << Color::DIM << "Material      : " << Color::R << codigoMaterial << "\n"
             << "      " << Color::DIM << "Fecha prestamo: " << Color::R << fechaPrestamo << "\n"
             << "      " << Color::DIM << "Devolver antes: " << Color::R << fechaDevEsperada << "\n";
        if (renovaciones > 0)
            cout << "      " << Color::DIM << "Renovaciones  : " << Color::R << renovaciones << "/" << MAX_RENOVACIONES << "\n";
        if (!activo) {
            cout << "      " << Color::DIM << "Devuelto      : " << Color::R << fechaDevReal << "\n";
            if (multa > 0)
                cout << "      " << Color::ROJO << "Multa cobrada : S/. " << fixed << setprecision(2) << multa << Color::R << "\n";
            else
                cout << "      " << Color::VERDE << "Estado        : Devuelto a tiempo" << Color::R << "\n";
        } else if (estaVencido()) {
            cout << "      " << Color::B << Color::ROJO << "▸▸▸ VENCIDO - Multa: S/. " << fixed << setprecision(2)
                 << calcularMultaActual() << " ◂◂◂" << Color::R << "\n";
        } else {
            int dr = diasRestantes();
            if (dr <= 2)
                cout << "      " << Color::AMARILLO << "Dias restantes: " << dr << " (¡pronto vence!)" << Color::R << "\n";
            else
                cout << "      " << Color::VERDE << "Dias restantes: " << dr << Color::R << "\n";
        }
    }

    string serializar(char d) const {
        return to_string(id) + string(1,d) + dniUsuario + d + codigoMaterial + d +
               fechaPrestamo.aTexto() + d + fechaDevEsperada.aTexto() + d +
               (activo ? "" : fechaDevReal.aTexto()) + d +
               to_string(multa) + d + (activo ? "1" : "0") + d +
               to_string(renovaciones);
    }

    static int getSiguienteId() { return siguienteId; }
};
int Prestamo::siguienteId = 1;

// ============================================================================
// SECCION 10: TEMPLATE INVENTARIO (3.6, 3.8, 3.9, 3.11)
// Demuestra: Plantilla de clase (3.11), binding estatico (3.6) - el compilador
//            genera codigo especifico para cada tipo T en compilacion,
//            programacion generica (3.9) - funciona con cualquier tipo,
//            introduccion plantillas (3.8), STL, smart pointers, lambdas
// ============================================================================
template<typename T>
class Inventario {
private:
    vector<unique_ptr<T>> items;
    string nombre;

public:
    explicit Inventario(const string& n = "Inventario") : nombre(n) {}

    void agregar(unique_ptr<T> item) {
        items.push_back(std::move(item));
    }

    // --- Sobrecarga += para agregar ---
    Inventario& operator+=(unique_ptr<T> item) {
        items.push_back(std::move(item));
        return *this;
    }

    // --- Sobrecarga [] para acceso por indice ---
    T& operator[](size_t index) {
        if (index >= items.size())
            throw out_of_range("Indice " + to_string(index) + " fuera de rango.");
        return *items[index];
    }

    const T& operator[](size_t index) const {
        if (index >= items.size())
            throw out_of_range("Indice " + to_string(index) + " fuera de rango.");
        return *items[index];
    }

    // --- Busqueda con predicado (lambda) ---
    template<typename Pred>
    T* buscar(Pred predicado) const {
        auto it = find_if(items.begin(), items.end(),
            [&predicado](const unique_ptr<T>& item) {
                return predicado(*item);
            });
        return (it != items.end()) ? it->get() : nullptr;
    }

    // --- Filtrado con predicado ---
    template<typename Pred>
    vector<T*> filtrar(Pred predicado) const {
        vector<T*> resultado;
        for (const auto& item : items) {
            if (predicado(*item)) resultado.push_back(item.get());
        }
        return resultado;
    }

    // --- Eliminacion con predicado ---
    template<typename Pred>
    bool eliminar(Pred predicado) {
        auto it = find_if(items.begin(), items.end(),
            [&predicado](const unique_ptr<T>& item) {
                return predicado(*item);
            });
        if (it != items.end()) {
            items.erase(it);
            return true;
        }
        return false;
    }

    // --- Iteracion (const y no-const) ---
    void paraCada(function<void(const T&)> accion) const {
        for (const auto& item : items) accion(*item);
    }

    void paraCada(function<void(T&)> accion) {
        for (auto& item : items) accion(*item);
    }

    // --- Ordenar ---
    void ordenar() {
        sort(items.begin(), items.end(),
            [](const unique_ptr<T>& a, const unique_ptr<T>& b) {
                return *a < *b;
            });
    }

    size_t cantidad() const { return items.size(); }
    bool   estaVacio() const { return items.empty(); }
    string getNombre() const { return nombre; }

    vector<T*> obtenerTodos() const {
        vector<T*> resultado;
        for (const auto& item : items) resultado.push_back(item.get());
        return resultado;
    }
};

// ============================================================================
// SECCION 11: PLANTILLAS DE FUNCIONES (3.6, 3.8, 3.10)
// Demuestra: Plantillas de funciones (3.10), binding estatico (3.6) - el tipo
//            se resuelve en tiempo de compilacion, no en ejecucion
// ============================================================================
template<typename T>
void mostrarColeccion(const vector<T*>& items, const string& titulo) {
    if (items.empty()) {
        cout << "\n  No se encontraron " << titulo << ".\n";
        return;
    }
    cout << "\n  " << titulo << " (" << items.size() << " resultado(s)):\n";
    cout << "  ";
    for (int i = 0; i < ANCHO; i++) cout << "-";
    cout << "\n";
    for (size_t i = 0; i < items.size(); i++) {
        cout << "\n  #" << (i + 1) << "\n";
        items[i]->mostrar();
    }
    cout << "  ";
    for (int i = 0; i < ANCHO; i++) cout << "-";
    cout << "\n";
}

template<typename T, typename Clave>
void ordenarPor(vector<T*>& items, function<Clave(const T&)> extractor) {
    sort(items.begin(), items.end(),
        [&extractor](const T* a, const T* b) {
            return extractor(*a) < extractor(*b);
        });
}

// ============================================================================
// SECCION 11.5: HERENCIA PROTEGIDA Y PRIVADA (2.13)
// Demuestra: Las tres formas de herencia (public, protected, private)
// + Clase amiga (2.6) con friend class
// ============================================================================

// Herencia protegida: RegistroAuditoria hereda protected de Fecha.
// Los miembros publicos de Fecha se vuelven protected en RegistroAuditoria,
// impidiendo acceso directo desde fuera pero permitiendolo a clases derivadas.
class RegistroAuditoria : protected Fecha {
private:
    string accion;
    string detalle;

public:
    RegistroAuditoria(const string& acc, const string& det)
        : Fecha(Fecha::hoy()), accion(acc), detalle(det) {}

    string getAccion() const { return accion; }
    string getDetalle() const { return detalle; }
    string getFechaRegistro() const { return aTexto(); } // aTexto() accesible internamente (protected)

    // friend class: Auditor tiene acceso total a los miembros privados de RegistroAuditoria
    friend class Auditor;
};

// Herencia privada: HistorialAccesos hereda private de vector<RegistroAuditoria>.
// Usa vector internamente para almacenamiento pero NO expone la interfaz de vector
// al exterior (encapsulamiento estricto). Solo expone lo que decide.
class HistorialAccesos : private vector<RegistroAuditoria> {
public:
    void registrar(const string& accion, const string& detalle) {
        push_back(RegistroAuditoria(accion, detalle));
    }

    size_t totalRegistros() const { return size(); }

    string ultimoRegistro() const {
        if (empty()) return "Sin registros";
        return back().getFechaRegistro() + " - " + back().getAccion() + ": " + back().getDetalle();
    }

    void mostrarUltimos(int n) const {
        int inicio = (int)size() - n;
        if (inicio < 0) inicio = 0;
        for (size_t i = inicio; i < size(); i++) {
            const auto& r = (*this)[i];
            cout << "  " << Color::DIM << r.getFechaRegistro() << " " << Color::R
                 << r.getAccion() << ": " << r.getDetalle() << "\n";
        }
    }
};

// Clase amiga (2.6): Auditor tiene acceso a los miembros privados de RegistroAuditoria
// gracias a la declaracion friend class Auditor dentro de RegistroAuditoria.
class Auditor {
public:
    static string inspeccionarRegistro(const RegistroAuditoria& reg) {
        // Accede directamente a miembros privados gracias a friend class
        return "[AUDIT] " + reg.accion + " | " + reg.detalle + " | " + reg.getFechaRegistro();
    }
};

// ============================================================================
// SECCION 12: GESTOR DE ARCHIVOS
// Demuestra: SRP (responsabilidad unica), manejo de archivos, robustez
// ============================================================================
class GestorArchivos {
public:
    static void guardarMateriales(const Inventario<MaterialBibliografico>& catalogo) {
        ofstream archivo(ARCHIVO_MATERIALES);
        if (!archivo.is_open()) throw ArchivoError(ARCHIVO_MATERIALES);
        catalogo.paraCada([&archivo](const MaterialBibliografico& m) {
            archivo << m.serializar(DELIM) << "\n";
        });
    }

    static void cargarMateriales(Inventario<MaterialBibliografico>& catalogo) {
        ifstream archivo(ARCHIVO_MATERIALES);
        if (!archivo.is_open()) return;
        string linea;
        int nlinea = 0;
        while (getline(archivo, linea)) {
            nlinea++;
            if (linea.empty()) continue;
            try {
                auto c = Utilidades::dividir(linea, DELIM);
                if (c.empty()) continue;
                if (c[0] == "L" && c.size() >= 7) {
                    catalogo.agregar(make_unique<Libro>(
                        c[1], c[2], stoi(c[3]), stoi(c[4]), c[5], stoi(c[6])));
                } else if (c[0] == "R" && c.size() >= 7) {
                    catalogo.agregar(make_unique<Revista>(
                        c[1], c[2], stoi(c[3]), stoi(c[4]), stoi(c[5]), c[6]));
                } else if (c[0] == "T" && c.size() >= 8) {
                    catalogo.agregar(make_unique<Tesis>(
                        c[1], c[2], stoi(c[3]), stoi(c[4]), c[5], c[6], stoi(c[7])));
                }
            } catch (...) {
                cerr << "  [Advertencia] Linea " << nlinea
                     << " de " << ARCHIVO_MATERIALES << " omitida.\n";
            }
        }
    }

    static void guardarUsuarios(const vector<unique_ptr<Usuario>>& usuarios) {
        ofstream archivo(ARCHIVO_USUARIOS);
        if (!archivo.is_open()) throw ArchivoError(ARCHIVO_USUARIOS);
        for (const auto& u : usuarios) {
            archivo << u->serializar(DELIM) << "\n";
        }
    }

    static void cargarUsuarios(vector<unique_ptr<Usuario>>& usuarios) {
        ifstream archivo(ARCHIVO_USUARIOS);
        if (!archivo.is_open()) return;
        string linea;
        int nlinea = 0;
        while (getline(archivo, linea)) {
            nlinea++;
            if (linea.empty()) continue;
            try {
                auto c = Utilidades::dividir(linea, DELIM);
                if (c.size() >= 7) {
                    Fecha fr = Fecha::desdeTexto(c[5]);
                    usuarios.push_back(make_unique<Usuario>(c[0], c[1], c[2], c[3], c[4], fr, stoi(c[6])));
                } else if (c.size() == 6) {
                    Fecha fr = Fecha::desdeTexto(c[5]);
                    usuarios.push_back(make_unique<Usuario>(c[0], c[1], c[2], c[3], c[4], fr, 0));
                } else if (c.size() >= 5) {
                    usuarios.push_back(make_unique<Usuario>(c[0], c[1], c[2], c[3], c[4]));
                }
            } catch (...) {
                cerr << "  [Advertencia] Linea " << nlinea
                     << " de " << ARCHIVO_USUARIOS << " omitida.\n";
            }
        }
    }

    static void guardarPrestamos(const vector<Prestamo>& prestamos) {
        ofstream archivo(ARCHIVO_PRESTAMOS);
        if (!archivo.is_open()) throw ArchivoError(ARCHIVO_PRESTAMOS);
        for (const auto& p : prestamos) {
            archivo << p.serializar(DELIM) << "\n";
        }
    }

    static void cargarPrestamos(vector<Prestamo>& prestamos) {
        ifstream archivo(ARCHIVO_PRESTAMOS);
        if (!archivo.is_open()) return;
        string linea;
        int nlinea = 0;
        while (getline(archivo, linea)) {
            nlinea++;
            if (linea.empty()) continue;
            try {
                auto c = Utilidades::dividir(linea, DELIM);
                if (c.size() >= 8) {
                    Fecha fp = Fecha::desdeTexto(c[3]);
                    Fecha fde = Fecha::desdeTexto(c[4]);
                    Fecha fdr;
                    if (!c[5].empty()) fdr = Fecha::desdeTexto(c[5]);
                    double m = stod(c[6]);
                    bool act = (c[7] == "1");
                    int ren = (c.size() >= 9) ? stoi(c[8]) : 0;
                    prestamos.emplace_back(stoi(c[0]), c[1], c[2], fp, fde, fdr, m, act, ren);
                }
            } catch (...) {
                cerr << "  [Advertencia] Linea " << nlinea
                     << " de " << ARCHIVO_PRESTAMOS << " omitida.\n";
            }
        }
    }
};

// ============================================================================
// SECCION 13: FUNCIONES DE UI - Interfaz con colores UCSM
// ============================================================================
void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void mostrarLinea(int ancho = ANCHO) {
    cout << Color::AZUL << "  ";
    cout << "═";
    for (int i = 0; i < ancho; i++) cout << "═";
    cout << "═" << Color::R << "\n";
}

void mostrarLineaSuperior(int ancho = ANCHO) {
    cout << Color::AZUL << "  ╔";
    for (int i = 0; i < ancho; i++) cout << "═";
    cout << "╗" << Color::R << "\n";
}

void mostrarLineaInferior(int ancho = ANCHO) {
    cout << Color::AZUL << "  ╚";
    for (int i = 0; i < ancho; i++) cout << "═";
    cout << "╝" << Color::R << "\n";
}

void mostrarLineaMedia(int ancho = ANCHO) {
    cout << Color::AZUL << "  ╠";
    for (int i = 0; i < ancho; i++) cout << "═";
    cout << "╣" << Color::R << "\n";
}

void mostrarEncabezado(const string& titulo) {
    cout << "\n";
    mostrarLineaSuperior();
    int pad = (ANCHO - (int)titulo.size()) / 2;
    if (pad < 0) pad = 0;
    cout << Color::AZUL << "  ║" << Color::R
         << Color::B << Color::BLANCO << string(pad, ' ') << titulo
         << string(ANCHO - pad - (int)titulo.size(), ' ')
         << Color::R << Color::AZUL << "║" << Color::R << "\n";
    mostrarLineaInferior();
}

void mostrarMenuHeader(const string& titulo) {
    cout << "\n";
    cout << Color::AZUL << "     ☩ ★ ☾" << Color::R << "  ";
    cout << Color::ORO << Color::B << "BIBLIOTECA UCSM" << Color::R;
    cout << Color::GRIS << "  │  " << Fecha::hoy().aTexto() << Color::R << "\n";
    cout << Color::AZUL << "     ─────────────────────────────────────────────" << Color::R << "\n";
    cout << "\n";
    mostrarLineaSuperior();
    int pad = (ANCHO - (int)titulo.size()) / 2;
    if (pad < 0) pad = 0;
    cout << Color::AZUL << "  ║" << Color::R
         << Color::B << Color::BLANCO << string(pad, ' ') << titulo
         << string(ANCHO - pad - (int)titulo.size(), ' ')
         << Color::R << Color::AZUL << "║" << Color::R << "\n";
    mostrarLineaMedia();
    cout << Color::AZUL << "  ║" << string(ANCHO, ' ') << "║" << Color::R << "\n";
}

void mostrarOpcion(int n, const string& texto) {
    string num = "  [" + to_string(n) + "]";
    string contenido = num + " ▸ " + texto;
    int relleno = ANCHO - (int)contenido.size();
    if (relleno < 0) relleno = 0;
    cout << Color::AZUL << "  ║" << Color::R
         << Color::CYAN << num << Color::R
         << Color::BLANCO << " ▸ " << texto << Color::R
         << string(relleno, ' ')
         << Color::AZUL << "║" << Color::R << "\n";
}

void mostrarError(const string& msg) {
    cout << "\n  " << Color::B << Color::ROJO << "✖ " << msg << Color::R << "\n";
}

void mostrarExito(const string& msg) {
    cout << "\n  " << Color::B << Color::VERDE << "✔ " << msg << Color::R << "\n";
}

void mostrarInfo(const string& msg) {
    cout << "\n  " << Color::CYAN << "◆ " << msg << Color::R << "\n";
}

void mostrarAdvertencia(const string& msg) {
    cout << "\n  " << Color::B << Color::AMARILLO << "⚠ " << msg << Color::R << "\n";
}

void pausar() {
    cout << "\n  " << Color::DIM << "Presione Enter para continuar..." << Color::R;
    string tmp;
    getline(cin, tmp);
}

// ============================================================================
// SECCION 14: CLASE SISTEMA LIBRERIA (CONTROLADOR)
// Demuestra: Composicion, DIP (depende de abstracciones), SRP en metodos
// ============================================================================
class SistemaLibreria {
private:
    Inventario<MaterialBibliografico> catalogo;
    vector<unique_ptr<Usuario>>       usuarios;
    vector<Prestamo>                  prestamos;
    HistorialAccesos                  historial; // Herencia privada (2.13) + friend class (2.6)

    // --- Helpers internos ---
    MaterialBibliografico* encontrarMaterial(const string& codigo) {
        return catalogo.buscar([&codigo](const MaterialBibliografico& m) {
            return m.getCodigo() == codigo;
        });
    }

    Usuario* encontrarUsuario(const string& dni) {
        for (const auto& u : usuarios) {
            if (u->getDni() == dni) return u.get();
        }
        return nullptr;
    }

    Usuario* encontrarUsuarioPorCodigo(const string& cod) {
        for (const auto& u : usuarios) {
            if (u->getCodigoEstudiante() == cod) return u.get();
        }
        return nullptr;
    }

    bool existeCodigo(const string& codigo) {
        return encontrarMaterial(codigo) != nullptr;
    }

    bool existeDni(const string& dni) {
        return encontrarUsuario(dni) != nullptr;
    }

    bool existeCodigoEstudiante(const string& cod) {
        return encontrarUsuarioPorCodigo(cod) != nullptr;
    }

    int contarPrestamosActivos(const string& dni) {
        int count = 0;
        for (const auto& p : prestamos) {
            if (p.getDniUsuario() == dni && p.estaActivo()) count++;
        }
        return count;
    }

    bool tienePrestamoVencido(const string& dni) {
        for (const auto& p : prestamos) {
            if (p.getDniUsuario() == dni && p.estaVencido()) return true;
        }
        return false;
    }

    bool tienePrestamoDeMaterial(const string& dni, const string& codMat) {
        for (const auto& p : prestamos) {
            if (p.getDniUsuario() == dni && p.getCodigoMaterial() == codMat && p.estaActivo())
                return true;
        }
        return false;
    }

    bool materialTienePrestamosActivos(const string& codigo) {
        for (const auto& p : prestamos) {
            if (p.getCodigoMaterial() == codigo && p.estaActivo()) return true;
        }
        return false;
    }

    bool usuarioTienePrestamosActivos(const string& dni) {
        for (const auto& p : prestamos) {
            if (p.getDniUsuario() == dni && p.estaActivo()) return true;
        }
        return false;
    }

    // --- CARGA Y GUARDADO ---
    void cargarDatos() {
        try { GestorArchivos::cargarMateriales(catalogo); }
        catch (const exception& e) { cerr << "  [!] " << e.what() << "\n"; }
        try { GestorArchivos::cargarUsuarios(usuarios); }
        catch (const exception& e) { cerr << "  [!] " << e.what() << "\n"; }
        try { GestorArchivos::cargarPrestamos(prestamos); }
        catch (const exception& e) { cerr << "  [!] " << e.what() << "\n"; }
    }

    void guardarDatos() {
        try {
            GestorArchivos::guardarMateriales(catalogo);
            GestorArchivos::guardarUsuarios(usuarios);
            GestorArchivos::guardarPrestamos(prestamos);
        } catch (const ArchivoError& e) {
            mostrarError(e.what());
        }
    }

    // ================================================================
    // MENU: GESTION DE MATERIALES
    // ================================================================
    void agregarLibro() {
        mostrarEncabezado("AGREGAR NUEVO LIBRO");
        string codigo = Validador::leerCodigo("Codigo del libro: ");
        if (existeCodigo(codigo)) { throw CodigoDuplicado(codigo); }
        string titulo   = Validador::leerCadena("Titulo: ", 2, 100);
        string autor    = Validador::leerCadena("Autor: ", 2, 80);
        int    paginas  = Validador::leerEntero("Numero de paginas: ", 1, 50000);
        int    cantidad = Validador::leerEntero("Cantidad de ejemplares: ", 1, 9999);
        catalogo.agregar(make_unique<Libro>(codigo, titulo, cantidad, cantidad, autor, paginas));
        mostrarExito("Libro '" + titulo + "' agregado exitosamente.");
    }

    void agregarRevista() {
        mostrarEncabezado("AGREGAR NUEVA REVISTA");
        string codigo  = Validador::leerCodigo("Codigo de la revista: ");
        if (existeCodigo(codigo)) { throw CodigoDuplicado(codigo); }
        string titulo  = Validador::leerCadena("Titulo: ", 2, 100);
        int    edicion = Validador::leerEntero("Numero de edicion: ", 1, 99999);
        string mes     = Validador::leerMes("Mes de publicacion: ");
        int    cantidad = Validador::leerEntero("Cantidad de ejemplares: ", 1, 9999);
        catalogo.agregar(make_unique<Revista>(codigo, titulo, cantidad, cantidad, edicion, mes));
        mostrarExito("Revista '" + titulo + "' agregada exitosamente.");
    }

    void agregarTesis() {
        mostrarEncabezado("AGREGAR NUEVA TESIS");
        string codigo  = Validador::leerCodigo("Codigo de la tesis: ");
        if (existeCodigo(codigo)) { throw CodigoDuplicado(codigo); }
        string titulo  = Validador::leerCadena("Titulo: ", 2, 150);
        string autor   = Validador::leerCadena("Autor (tesista): ", 2, 80);
        string carrera = Validador::leerCadena("Carrera/Programa: ", 2, 80);
        int    anio    = Validador::leerEntero("Anio de publicacion: ", 1950, 2100);
        int    cantidad = Validador::leerEntero("Cantidad de ejemplares: ", 1, 9999);
        catalogo.agregar(make_unique<Tesis>(codigo, titulo, cantidad, cantidad, autor, carrera, anio));
        mostrarExito("Tesis '" + titulo + "' agregada exitosamente.");
    }

    void buscarMaterial() {
        mostrarEncabezado("BUSCAR MATERIAL");
        cout << "  |  [1] Buscar por codigo                          |\n";
        cout << "  |  [2] Buscar por titulo (parcial)                |\n";
        cout << "  |  [3] Buscar por tipo                            |\n";
        mostrarLineaInferior();
        int opc = Validador::leerEntero("Seleccione opcion: ", 1, 3);

        if (opc == 1) {
            string codigo = Validador::leerCodigo("Codigo a buscar: ");
            MaterialBibliografico* mat = encontrarMaterial(codigo);
            if (!mat) throw MaterialNoEncontrado(codigo);
            cout << "\n  Material encontrado:\n";
            cout << "  ";
            for (int i = 0; i < ANCHO; i++) cout << "-";
            cout << "\n";
            mat->mostrar();
        } else if (opc == 2) {
            string consulta = Validador::leerCadena("Titulo a buscar: ", 1, 100);
            string cl = Utilidades::aMinusculas(consulta);
            auto resultados = catalogo.filtrar([&cl](const MaterialBibliografico& m) {
                return Utilidades::aMinusculas(m.getTitulo()).find(cl) != string::npos;
            });
            mostrarColeccion(resultados, "Resultados de busqueda");
        } else {
            cout << "  Tipos: [1] Libro  [2] Revista  [3] Tesis\n";
            int tipo = Validador::leerEntero("Tipo: ", 1, 3);
            string tipoStr = (tipo == 1) ? "Libro" : (tipo == 2) ? "Revista" : "Tesis";
            auto resultados = catalogo.filtrar([&tipoStr](const MaterialBibliografico& m) {
                return m.getTipo() == tipoStr;
            });
            mostrarColeccion(resultados, tipoStr + "s registrados");
        }
    }

    void editarMaterial() {
        mostrarEncabezado("EDITAR MATERIAL");
        string codigo = Validador::leerCodigo("Codigo del material a editar: ");
        MaterialBibliografico* mat = encontrarMaterial(codigo);
        if (!mat) throw MaterialNoEncontrado(codigo);

        cout << "\n  Material actual:\n";
        mat->mostrar();
        cout << "\n  Ingrese nuevos valores (Enter para mantener actual):\n";
        cout << "  ";
        for (int i = 0; i < ANCHO; i++) cout << "-";
        cout << "\n";

        string nuevoTitulo = Validador::leerCadenaOpcional("Titulo", mat->getTitulo());
        mat->setTitulo(nuevoTitulo);

        int nuevaCant = Validador::leerEnteroOpcional("Cantidad total", mat->getCantidadTotal(), 1, 9999);
        try {
            mat->setCantidadTotal(nuevaCant);
        } catch (const EntradaInvalida& e) {
            mostrarError(e.what());
            mostrarInfo("Se mantiene la cantidad actual.");
        }

        mat->editarCamposEspecificos();
        mostrarExito("Material actualizado correctamente.");
    }

    void eliminarMaterial() {
        mostrarEncabezado("ELIMINAR MATERIAL");
        string codigo = Validador::leerCodigo("Codigo del material a eliminar: ");
        MaterialBibliografico* mat = encontrarMaterial(codigo);
        if (!mat) throw MaterialNoEncontrado(codigo);

        if (materialTienePrestamosActivos(codigo)) {
            mostrarError("No se puede eliminar. El material tiene prestamos activos.");
            return;
        }

        cout << "\n  Material a eliminar:\n";
        mat->mostrar();
        if (!Validador::confirmar("Esta seguro de eliminar este material?")) {
            mostrarInfo("Operacion cancelada.");
            return;
        }

        catalogo.eliminar([&codigo](const MaterialBibliografico& m) {
            return m.getCodigo() == codigo;
        });
        mostrarExito("Material eliminado correctamente.");
    }

    void mostrarCatalogo() {
        mostrarEncabezado("CATALOGO COMPLETO");
        if (catalogo.estaVacio()) {
            mostrarInfo("No hay materiales registrados.");
            return;
        }
        auto todos = catalogo.obtenerTodos();
        mostrarColeccion(todos, "Materiales en el catalogo");
        cout << "\n  Total instancias en memoria: " << MaterialBibliografico::getTotalInstancias() << "\n";
    }

    void menuMateriales() {
        while (true) {
            limpiarPantalla();
            mostrarMenuHeader("GESTION DE MATERIALES");
            mostrarOpcion(1, "Agregar Libro");
            mostrarOpcion(2, "Agregar Revista");
            mostrarOpcion(3, "Agregar Tesis");
            mostrarOpcion(4, "Buscar Material");
            mostrarOpcion(5, "Editar Material");
            mostrarOpcion(6, "Eliminar Material");
            mostrarOpcion(7, "Mostrar Catalogo Completo");
            mostrarOpcion(8, "Volver al Menu Principal");
            cout << Color::AZUL << "  ║" << string(ANCHO, ' ') << "║" << Color::R << "\n";
            mostrarLineaInferior();

            int opc = Validador::leerEntero("Seleccione opcion: ", 1, 8);
            if (opc == 8) return;

            try {
                switch (opc) {
                    case 1: agregarLibro();     break;
                    case 2: agregarRevista();    break;
                    case 3: agregarTesis();      break;
                    case 4: buscarMaterial();    break;
                    case 5: editarMaterial();    break;
                    case 6: eliminarMaterial();  break;
                    case 7: mostrarCatalogo();   break;
                }
            } catch (const ExcepcionSistema& e) {
                mostrarError(e.what());
            } catch (const exception& e) {
                mostrarError(string("Error inesperado: ") + e.what());
            }
            pausar();
        }
    }

    // ================================================================
    // MENU: GESTION DE USUARIOS
    // ================================================================
    void registrarUsuario() {
        mostrarEncabezado("REGISTRAR NUEVO USUARIO");
        string dni = Validador::leerDNI("DNI (8 digitos): ");
        if (existeDni(dni)) {
            mostrarError("Ya existe un usuario con DNI '" + dni + "'.");
            return;
        }
        string codEst = Validador::leerCodigoEstudiante("Codigo estudiantil: ");
        if (existeCodigoEstudiante(codEst)) {
            mostrarError("Ya existe un usuario con codigo estudiantil '" + codEst + "'.");
            return;
        }
        string nombre   = Validador::leerCadena("Nombre completo: ", 2, 80);
        string email    = Validador::leerEmail("Email: ");
        string telefono = Validador::leerTelefono("Telefono: ");

        usuarios.push_back(make_unique<Usuario>(dni, codEst, nombre, email, telefono));
        mostrarExito("Usuario '" + nombre + "' registrado exitosamente.");
    }

    void buscarUsuario() {
        mostrarEncabezado("BUSCAR USUARIO");
        cout << "  |  [1] Buscar por DNI                             |\n";
        cout << "  |  [2] Buscar por Codigo Estudiantil              |\n";
        cout << "  |  [3] Buscar por Nombre (parcial)                |\n";
        mostrarLineaInferior();
        int opc = Validador::leerEntero("Seleccione opcion: ", 1, 3);

        if (opc == 1) {
            string dni = Validador::leerDNI("DNI a buscar: ");
            Usuario* u = encontrarUsuario(dni);
            if (!u) throw UsuarioNoEncontrado(dni);
            cout << "\n  Usuario encontrado:\n";
            u->mostrar();
        } else if (opc == 2) {
            string cod = Validador::leerCodigoEstudiante("Codigo a buscar: ");
            Usuario* u = encontrarUsuarioPorCodigo(cod);
            if (!u) throw UsuarioNoEncontrado(cod);
            cout << "\n  Usuario encontrado:\n";
            u->mostrar();
        } else {
            string nombre = Validador::leerCadena("Nombre a buscar: ", 1, 80);
            string nl = Utilidades::aMinusculas(nombre);
            vector<Usuario*> resultados;
            for (const auto& u : usuarios) {
                if (Utilidades::aMinusculas(u->getNombre()).find(nl) != string::npos) {
                    resultados.push_back(u.get());
                }
            }
            if (resultados.empty()) {
                mostrarInfo("No se encontraron usuarios con ese nombre.");
            } else {
                cout << "\n  Usuarios encontrados (" << resultados.size() << "):\n";
                for (auto* u : resultados) {
                    cout << "  ";
                    for (int i = 0; i < ANCHO; i++) cout << "-";
                    cout << "\n";
                    u->mostrar();
                }
            }
        }
    }

    void editarUsuario() {
        mostrarEncabezado("EDITAR USUARIO");
        string dni = Validador::leerDNI("DNI del usuario a editar: ");
        Usuario* u = encontrarUsuario(dni);
        if (!u) throw UsuarioNoEncontrado(dni);

        cout << "\n  Datos actuales del usuario:\n";
        u->mostrar();
        cout << "\n  Ingrese nuevos valores (Enter para mantener actual):\n";

        string nuevoNombre = Validador::leerCadenaOpcional("Nombre", u->getNombre());
        string nuevoEmail  = Validador::leerCadenaOpcional("Email", u->getEmail());
        string nuevoTel    = Validador::leerCadenaOpcional("Telefono", u->getTelefono());

        // Interfaz fluida (method chaining)
        u->setNombre(nuevoNombre).setEmail(nuevoEmail).setTelefono(nuevoTel);

        mostrarExito("Usuario actualizado correctamente.");
    }

    void eliminarUsuario() {
        mostrarEncabezado("ELIMINAR USUARIO");
        string dni = Validador::leerDNI("DNI del usuario a eliminar: ");
        Usuario* u = encontrarUsuario(dni);
        if (!u) throw UsuarioNoEncontrado(dni);

        if (usuarioTienePrestamosActivos(dni)) {
            mostrarError("No se puede eliminar. El usuario tiene prestamos activos.");
            return;
        }

        cout << "\n  Usuario a eliminar:\n";
        u->mostrar();
        if (!Validador::confirmar("Esta seguro de eliminar este usuario?")) {
            mostrarInfo("Operacion cancelada.");
            return;
        }

        auto it = find_if(usuarios.begin(), usuarios.end(),
            [&dni](const unique_ptr<Usuario>& usr) { return usr->getDni() == dni; });
        if (it != usuarios.end()) usuarios.erase(it);
        mostrarExito("Usuario eliminado correctamente.");
    }

    void mostrarUsuarios() {
        mostrarEncabezado("LISTA DE USUARIOS");
        if (usuarios.empty()) {
            mostrarInfo("No hay usuarios registrados.");
            return;
        }
        for (size_t i = 0; i < usuarios.size(); i++) {
            cout << "\n  #" << (i + 1) << "\n";
            usuarios[i]->mostrar();
            cout << "  ";
            for (int j = 0; j < ANCHO; j++) cout << "-";
            cout << "\n";
        }
        cout << "\n  Total usuarios: " << usuarios.size()
             << " | Total registrados (historico): " << Usuario::getTotalRegistrados() << "\n";
    }

    void menuUsuarios() {
        while (true) {
            limpiarPantalla();
            mostrarMenuHeader("GESTION DE USUARIOS");
            mostrarOpcion(1, "Registrar Usuario");
            mostrarOpcion(2, "Buscar Usuario");
            mostrarOpcion(3, "Editar Usuario");
            mostrarOpcion(4, "Eliminar Usuario");
            mostrarOpcion(5, "Mostrar Todos los Usuarios");
            mostrarOpcion(6, "Volver al Menu Principal");
            cout << Color::AZUL << "  ║" << string(ANCHO, ' ') << "║" << Color::R << "\n";
            mostrarLineaInferior();

            int opc = Validador::leerEntero("Seleccione opcion: ", 1, 6);
            if (opc == 6) return;

            try {
                switch (opc) {
                    case 1: registrarUsuario(); break;
                    case 2: buscarUsuario();    break;
                    case 3: editarUsuario();    break;
                    case 4: eliminarUsuario();  break;
                    case 5: mostrarUsuarios();  break;
                }
            } catch (const ExcepcionSistema& e) {
                mostrarError(e.what());
            } catch (const exception& e) {
                mostrarError(string("Error inesperado: ") + e.what());
            }
            pausar();
        }
    }

    // ================================================================
    // MENU: GESTION DE PRESTAMOS
    // ================================================================
    void registrarPrestamo() {
        mostrarEncabezado("REGISTRAR NUEVO PRESTAMO");

        if (usuarios.empty()) {
            mostrarError("No hay usuarios registrados. Registre un usuario primero.");
            return;
        }
        if (catalogo.estaVacio()) {
            mostrarError("No hay materiales en el catalogo. Agregue materiales primero.");
            return;
        }

        string dni = Validador::leerDNI("DNI del usuario: ");
        Usuario* usuario = encontrarUsuario(dni);
        if (!usuario) throw UsuarioNoEncontrado(dni);

        cout << "  Usuario: " << *usuario << "\n";

        if (tienePrestamoVencido(dni)) {
            mostrarError("El usuario tiene prestamos vencidos. Debe devolver primero.");
            return;
        }

        int activos = contarPrestamosActivos(dni);
        if (activos >= MAX_PRESTAMOS_POR_USUARIO) {
            throw LimitePrestamos(dni);
        }

        cout << "  Prestamos activos: " << activos << "/" << MAX_PRESTAMOS_POR_USUARIO << "\n\n";

        string codMat = Validador::leerCodigo("Codigo del material: ");
        MaterialBibliografico* material = encontrarMaterial(codMat);
        if (!material) throw MaterialNoEncontrado(codMat);

        cout << "  Material: " << *material << "\n";

        if (tienePrestamoDeMaterial(dni, codMat)) {
            mostrarError("El usuario ya tiene este material en prestamo.");
            return;
        }

        if (!material->estaDisponible()) throw SinStock(codMat);

        if (!Validador::confirmar("Confirmar prestamo?")) {
            mostrarInfo("Prestamo cancelado.");
            return;
        }

        material->prestar();
        prestamos.emplace_back(dni, codMat);

        const Prestamo& nuevo = prestamos.back();
        mostrarExito("Prestamo registrado exitosamente.");
        cout << "  Fecha de prestamo    : " << nuevo.getFechaPrestamo() << "\n";
        cout << "  Fecha limite devolucion: " << nuevo.getFechaDevEsperada() << "\n";
        cout << "  Dias para devolver   : " << DIAS_PRESTAMO << "\n";
    }

    void devolverMaterial() {
        mostrarEncabezado("DEVOLVER MATERIAL");

        string dni = Validador::leerDNI("DNI del usuario: ");
        Usuario* usuario = encontrarUsuario(dni);
        if (!usuario) throw UsuarioNoEncontrado(dni);

        vector<Prestamo*> activos;
        for (auto& p : prestamos) {
            if (p.getDniUsuario() == dni && p.estaActivo()) {
                activos.push_back(&p);
            }
        }

        if (activos.empty()) {
            mostrarInfo("El usuario no tiene prestamos activos.");
            return;
        }

        cout << "\n  Prestamos activos de " << usuario->getNombre() << ":\n";
        for (size_t i = 0; i < activos.size(); i++) {
            cout << "\n  --- Opcion " << (i + 1) << " ---\n";
            activos[i]->mostrar();
        }

        int sel = Validador::leerEntero("Seleccione prestamo a devolver (numero): ", 1, (int)activos.size());
        Prestamo* prest = activos[sel - 1];

        MaterialBibliografico* material = encontrarMaterial(prest->getCodigoMaterial());
        if (material) material->devolver();

        prest->devolver();

        mostrarExito("Devolucion registrada.");
        cout << "  Fecha de devolucion: " << prest->getFechaDevReal() << "\n";
        if (prest->getMulta() > 0) {
            cout << "\n  *** MULTA POR RETRASO ***\n";
            cout << "  Dias de retraso: "
                 << prest->getFechaDevEsperada().diasHasta(prest->getFechaDevReal()) << "\n";
            cout << "  Multa a pagar  : S/. " << fixed << setprecision(2) << prest->getMulta() << "\n";
        } else {
            cout << "  Devuelto a tiempo. Sin multa.\n";
        }
    }

    void mostrarPrestamosActivos() {
        mostrarEncabezado("PRESTAMOS ACTIVOS");
        bool hayActivos = false;
        for (const auto& p : prestamos) {
            if (p.estaActivo()) {
                if (!hayActivos) hayActivos = true;
                p.mostrar();
                cout << "  ";
                for (int i = 0; i < ANCHO; i++) cout << "-";
                cout << "\n";
            }
        }
        if (!hayActivos) mostrarInfo("No hay prestamos activos.");
    }

    void mostrarHistorialPrestamos() {
        mostrarEncabezado("HISTORIAL DE PRESTAMOS");
        if (prestamos.empty()) {
            mostrarInfo("No hay prestamos registrados.");
            return;
        }
        cout << "  |  [1] Ver todos                                  |\n";
        cout << "  |  [2] Filtrar por usuario (DNI)                  |\n";
        cout << "  |  [3] Filtrar por material (codigo)              |\n";
        mostrarLineaInferior();
        int opc = Validador::leerEntero("Seleccione opcion: ", 1, 3);

        vector<const Prestamo*> filtrados;
        if (opc == 1) {
            for (const auto& p : prestamos) filtrados.push_back(&p);
        } else if (opc == 2) {
            string dni = Validador::leerDNI("DNI del usuario: ");
            for (const auto& p : prestamos) {
                if (p.getDniUsuario() == dni) filtrados.push_back(&p);
            }
        } else {
            string cod = Validador::leerCodigo("Codigo del material: ");
            for (const auto& p : prestamos) {
                if (p.getCodigoMaterial() == cod) filtrados.push_back(&p);
            }
        }

        if (filtrados.empty()) {
            mostrarInfo("No se encontraron prestamos.");
        } else {
            cout << "\n  Prestamos encontrados (" << filtrados.size() << "):\n";
            for (const auto* p : filtrados) {
                p->mostrar();
                cout << "  ";
                for (int i = 0; i < ANCHO; i++) cout << "-";
                cout << "\n";
            }
        }
    }

    void menuPrestamos() {
        while (true) {
            limpiarPantalla();
            mostrarMenuHeader("GESTION DE PRESTAMOS");
            mostrarOpcion(1, "Registrar Prestamo");
            mostrarOpcion(2, "Devolver Material");
            mostrarOpcion(3, "Renovar Prestamo");
            mostrarOpcion(4, "Ver Prestamos Activos");
            mostrarOpcion(5, "Historial de Prestamos");
            mostrarOpcion(6, "Volver al Menu Principal");
            cout << Color::AZUL << "  ║" << string(ANCHO, ' ') << "║" << Color::R << "\n";
            mostrarLineaInferior();

            int opc = Validador::leerEntero("Seleccione opcion: ", 1, 6);
            if (opc == 6) return;

            try {
                switch (opc) {
                    case 1: registrarPrestamo();        break;
                    case 2: devolverMaterial();          break;
                    case 3: renovarPrestamo();           break;
                    case 4: mostrarPrestamosActivos();   break;
                    case 5: mostrarHistorialPrestamos(); break;
                }
            } catch (const ExcepcionSistema& e) {
                mostrarError(e.what());
            } catch (const exception& e) {
                mostrarError(string("Error inesperado: ") + e.what());
            }
            pausar();
        }
    }

    // ================================================================
    // MENU: REPORTES Y ESTADISTICAS
    // ================================================================
    void reporteMaterialesMasPrestados() {
        mostrarEncabezado("MATERIALES MAS PRESTADOS");
        if (prestamos.empty()) {
            mostrarInfo("No hay prestamos registrados.");
            return;
        }
        map<string, int> conteo;
        for (const auto& p : prestamos) {
            conteo[p.getCodigoMaterial()]++;
        }
        vector<pair<string, int>> ranking(conteo.begin(), conteo.end());
        sort(ranking.begin(), ranking.end(),
            [](const pair<string,int>& a, const pair<string,int>& b) {
                return a.second > b.second;
            });

        cout << "\n  Ranking de materiales mas prestados:\n";
        cout << "  ";
        for (int i = 0; i < ANCHO; i++) cout << "-";
        cout << "\n";
        int pos = 1;
        for (const auto& par : ranking) {
            MaterialBibliografico* mat = encontrarMaterial(par.first);
            string nombre = mat ? mat->getTitulo() : par.first;
            string tipo   = mat ? mat->getTipo() : "?";
            cout << "  " << pos << ". [" << tipo << "] " << nombre
                 << " - " << par.second << " prestamo(s)\n";
            pos++;
            if (pos > 10) break;
        }
    }

    void reporteUsuariosConVencidos() {
        mostrarEncabezado("USUARIOS CON PRESTAMOS VENCIDOS");
        bool hay = false;
        for (const auto& u : usuarios) {
            if (tienePrestamoVencido(u->getDni())) {
                if (!hay) hay = true;
                cout << "\n  Usuario: " << *u << "\n";
                for (const auto& p : prestamos) {
                    if (p.getDniUsuario() == u->getDni() && p.estaVencido()) {
                        p.mostrar();
                    }
                }
                cout << "  ";
                for (int i = 0; i < ANCHO; i++) cout << "-";
                cout << "\n";
            }
        }
        if (!hay) mostrarInfo("No hay usuarios con prestamos vencidos.");
    }

    void reporteDisponibilidad() {
        mostrarEncabezado("DISPONIBILIDAD DE MATERIALES");
        auto disponibles = catalogo.filtrar([](const MaterialBibliografico& m) {
            return m.estaDisponible();
        });
        auto noDisponibles = catalogo.filtrar([](const MaterialBibliografico& m) {
            return !m.estaDisponible();
        });

        cout << "\n  DISPONIBLES (" << disponibles.size() << "):\n";
        for (auto* m : disponibles) cout << "    " << *m << "\n";

        if (!noDisponibles.empty()) {
            cout << "\n  SIN STOCK (" << noDisponibles.size() << "):\n";
            for (auto* m : noDisponibles) cout << "    " << *m << "\n";
        }
    }

    void reporteEstadisticas() {
        mostrarEncabezado("ESTADISTICAS GENERALES");
        int totalMat = (int)catalogo.cantidad();
        int totalUsr = (int)usuarios.size();
        int totalPrest = (int)prestamos.size();
        int activos = 0, vencidos = 0, devueltos = 0;
        double multasTotal = 0;
        for (const auto& p : prestamos) {
            if (p.estaActivo()) {
                activos++;
                if (p.estaVencido()) vencidos++;
            } else {
                devueltos++;
                multasTotal += p.getMulta();
            }
        }
        auto libros = catalogo.filtrar([](const MaterialBibliografico& m){ return m.getTipo() == "Libro"; });
        auto revistas = catalogo.filtrar([](const MaterialBibliografico& m){ return m.getTipo() == "Revista"; });
        auto tesis = catalogo.filtrar([](const MaterialBibliografico& m){ return m.getTipo() == "Tesis"; });

        cout << "\n  " << Color::B << Color::AZULB << "MATERIALES" << Color::R << "\n";
        cout << "    Total registrados  : " << Color::B << totalMat << Color::R << "\n";
        cout << "    Libros             : " << libros.size() << "\n";
        cout << "    Revistas           : " << revistas.size() << "\n";
        cout << "    Tesis              : " << tesis.size() << "\n";
        cout << "    Instancias memoria : " << MaterialBibliografico::getTotalInstancias() << "\n";
        cout << "\n  " << Color::B << Color::AZULB << "USUARIOS" << Color::R << "\n";
        cout << "    Total registrados  : " << Color::B << totalUsr << Color::R << "\n";
        cout << "    Historico creados  : " << Usuario::getTotalRegistrados() << "\n";
        cout << "\n  " << Color::B << Color::AZULB << "PRESTAMOS" << Color::R << "\n";
        cout << "    Total historico    : " << Color::B << totalPrest << Color::R << "\n";
        cout << "    Activos            : " << Color::CYAN << activos << Color::R << "\n";
        cout << "    Vencidos           : ";
        if (vencidos > 0) cout << Color::ROJO << vencidos << Color::R << "\n";
        else cout << Color::VERDE << "0" << Color::R << "\n";
        cout << "    Devueltos          : " << devueltos << "\n";
        cout << "    Multas cobradas    : " << Color::AMARILLO << "S/. " << fixed << setprecision(2) << multasTotal << Color::R << "\n";
        cout << "\n  " << Color::B << Color::AZULB << "SISTEMA" << Color::R << "\n";
        cout << "    Fecha actual       : " << Color::B << Fecha::hoy() << Color::R << "\n";
        cout << "    Dias de prestamo   : " << DIAS_PRESTAMO << "\n";
        cout << "    Multa por dia      : S/. " << fixed << setprecision(2) << MULTA_POR_DIA << "\n";
        cout << "    Multa maxima       : S/. " << fixed << setprecision(2) << MULTA_MAXIMA << "\n";
        cout << "    Max prestamos/user : " << MAX_PRESTAMOS_POR_USUARIO << "\n";
        cout << "    Max renovaciones   : " << MAX_RENOVACIONES << "\n";
    }

    void menuReportes() {
        while (true) {
            limpiarPantalla();
            mostrarMenuHeader("REPORTES Y ESTADISTICAS");
            mostrarOpcion(1, "Materiales Mas Prestados");
            mostrarOpcion(2, "Usuarios con Prestamos Vencidos");
            mostrarOpcion(3, "Disponibilidad de Materiales");
            mostrarOpcion(4, "Estadisticas Generales");
            mostrarOpcion(5, "Volver al Menu Principal");
            cout << Color::AZUL << "  ║" << string(ANCHO, ' ') << "║" << Color::R << "\n";
            mostrarLineaInferior();

            int opc = Validador::leerEntero("Seleccione opcion: ", 1, 5);
            if (opc == 5) return;

            try {
                switch (opc) {
                    case 1: reporteMaterialesMasPrestados(); break;
                    case 2: reporteUsuariosConVencidos();    break;
                    case 3: reporteDisponibilidad();         break;
                    case 4: reporteEstadisticas();           break;
                }
            } catch (const ExcepcionSistema& e) {
                mostrarError(e.what());
            } catch (const exception& e) {
                mostrarError(string("Error inesperado: ") + e.what());
            }
            pausar();
        }
    }

    // ================================================================
    // RENOVACION DE PRESTAMOS
    // ================================================================
    void renovarPrestamo() {
        mostrarEncabezado("RENOVAR PRESTAMO");
        string dni = Validador::leerDNI("DNI del usuario: ");
        Usuario* usuario = encontrarUsuario(dni);
        if (!usuario) throw UsuarioNoEncontrado(dni);

        vector<Prestamo*> activos;
        for (auto& p : prestamos) {
            if (p.getDniUsuario() == dni && p.estaActivo()) activos.push_back(&p);
        }
        if (activos.empty()) {
            mostrarInfo("El usuario no tiene prestamos activos para renovar.");
            return;
        }

        cout << "\n  Prestamos activos de " << Color::B << usuario->getNombre() << Color::R << ":\n";
        for (size_t i = 0; i < activos.size(); i++) {
            cout << "\n  --- Opcion " << (i + 1) << " ---\n";
            activos[i]->mostrar();
            cout << "    Renovaciones usadas: " << activos[i]->getRenovaciones()
                 << "/" << MAX_RENOVACIONES << "\n";
        }

        int sel = Validador::leerEntero("Seleccione prestamo a renovar: ", 1, (int)activos.size());
        Prestamo* prest = activos[sel - 1];

        if (prest->estaVencido()) {
            mostrarError("No se puede renovar un prestamo vencido. Debe devolver primero.");
            return;
        }
        if (prest->getRenovaciones() >= MAX_RENOVACIONES) {
            mostrarError("Se alcanzo el limite de " + to_string(MAX_RENOVACIONES) + " renovacion(es).");
            return;
        }

        prest->renovar(DIAS_RENOVACION);
        mostrarExito("Prestamo renovado exitosamente.");
        cout << "  Nueva fecha limite: " << Color::B << prest->getFechaDevEsperada() << Color::R << "\n";
        cout << "  Dias adicionales : " << DIAS_RENOVACION << "\n";
    }

public:
    SistemaLibreria() : catalogo("Catalogo Biblioteca UCSM") {}

    void mostrarBanner() const {
        cout << "\n";
        // Escudo UCSM estilizado + Libro abierto
        cout << Color::AZUL << "          ╔═══════════════════════════════════════╗\n";
        cout << "          ║" << Color::ORO << "     ☩  ★                ☾" << Color::AZUL << "          ║\n";
        cout << "          ║" << Color::BLANCO << "          ╱╲    ╱╲" << Color::AZUL << "                  ║\n";
        cout << "          ║" << Color::BLANCO << "         ╱  ╲╱╱  ╲" << Color::AZUL << "                 ║\n";
        cout << "          ║" << Color::CYAN << "     ┌─────────────────────┐" << Color::AZUL << "      ║\n";
        cout << "          ║" << Color::CYAN << "     │" << Color::ORO << "  ╔══╗  " << Color::BLANCO << Color::B << "B I B L I O" << Color::R << Color::CYAN << "  │" << Color::AZUL << "      ║\n";
        cout << "          ║" << Color::CYAN << "     │" << Color::ORO << "  ║" << Color::BLANCO << "≡≡" << Color::ORO << "║  " << Color::BLANCO << Color::B << "T E C A  " << Color::R << Color::CYAN << "  │" << Color::AZUL << "      ║\n";
        cout << "          ║" << Color::CYAN << "     │" << Color::ORO << "  ╚══╝  " << Color::BLANCO << Color::B << "U C S M  " << Color::R << Color::CYAN << "  │" << Color::AZUL << "      ║\n";
        cout << "          ║" << Color::CYAN << "     └─────────────────────┘" << Color::AZUL << "      ║\n";
        cout << "          ║" << Color::GRIS << "       ─── 1961 ───" << Color::AZUL << "                 ║\n";
        cout << "          ╚═══════════════════════════════════════╝\n" << Color::R;
        cout << Color::AZUL << Color::B
             << "     IN SCIENTIA ET FIDE EST FORTITUDO NOSTRA" << Color::R << "\n";
        cout << Color::CYAN
             << "        Universidad Catolica de Santa Maria" << Color::R << "\n";
        cout << Color::GRIS
             << "          Sistema de Gestion Bibliotecaria" << Color::R << "\n";
        cout << "\n";
    }

    void ejecutar() {
        Color::inicializar();

        #ifdef _WIN32
            system("chcp 65001 > nul");
        #endif

        limpiarPantalla();
        mostrarBanner();
        mostrarEncabezado("CARGANDO SISTEMA...");
        cargarDatos();

        cout << "  " << Color::CYAN << "Materiales cargados : " << Color::B << catalogo.cantidad() << Color::R << "\n";
        cout << "  " << Color::CYAN << "Usuarios cargados   : " << Color::B << usuarios.size() << Color::R << "\n";
        cout << "  " << Color::CYAN << "Prestamos cargados  : " << Color::B << prestamos.size() << Color::R << "\n";
        mostrarExito("Sistema listo.");
        pausar();

        while (true) {
            limpiarPantalla();
            // Mini logo compacto y Menu principal
            mostrarMenuHeader("MENU PRINCIPAL");
            mostrarOpcion(1, "Gestion de Materiales Bibliograficos");
            mostrarOpcion(2, "Gestion de Usuarios");
            mostrarOpcion(3, "Gestion de Prestamos y Devoluciones");
            mostrarOpcion(4, "Reportes y Estadisticas");
            mostrarOpcion(5, "Guardar y Salir");
            cout << Color::AZUL << "  ║" << string(ANCHO, ' ') << "║" << Color::R << "\n";
            // Info compacta
            string info = "Materiales: " + to_string(catalogo.cantidad()) +
                          "  Usuarios: " + to_string(usuarios.size()) +
                          "  Prestamos: " + to_string(prestamos.size());
            int padI = (ANCHO - (int)info.size()) / 2;
            if (padI < 0) padI = 0;
            cout << Color::AZUL << "  ║" << Color::R << Color::GRIS
                 << string(padI, ' ') << info
                 << string(ANCHO - padI - (int)info.size(), ' ')
                 << Color::R << Color::AZUL << "║" << Color::R << "\n";
            mostrarLineaInferior();

            int opc = Validador::leerEntero("Seleccione opcion: ", 1, 5);

            switch (opc) {
                case 1: menuMateriales(); break;
                case 2: menuUsuarios();   break;
                case 3: menuPrestamos();  break;
                case 4: menuReportes();   break;
                case 5:
                    mostrarEncabezado("GUARDANDO DATOS...");
                    guardarDatos();
                    mostrarExito("Todos los datos han sido guardados correctamente.");
                    cout << "\n";
                    cout << Color::AZUL;
                    cout << "  ╔══════════════════════════════════════════════════╗\n";
                    cout << "  ║" << Color::R << Color::ORO << Color::B
                         << "              HASTA PRONTO!                      " << Color::R
                         << Color::AZUL << "║\n";
                    cout << "  ║" << Color::R << Color::CYAN
                         << "   Gracias por usar el Sistema de Biblioteca     " << Color::R
                         << Color::AZUL << "║\n";
                    cout << "  ║" << Color::R << Color::BLANCO
                         << "   Universidad Catolica de Santa Maria           " << Color::R
                         << Color::AZUL << "║\n";
                    cout << "  ║" << Color::R << Color::GRIS
                         << "   IN SCIENTIA ET FIDE EST FORTITUDO NOSTRA      " << Color::R
                         << Color::AZUL << "║\n";
                    cout << "  ╚══════════════════════════════════════════════════╝\n";
                    cout << Color::R << "\n";
                    return;
            }
        }
    }

    void iniciarServidorGUI() {
        cargarDatos();
        
        httplib::Server svr;
        svr.set_mount_point("/", "./public");

        // 1. Stats
        svr.Get("/api/stats", [&](const httplib::Request&, httplib::Response& res) {
            string json = "{\"materiales\":" + to_string(catalogo.cantidad()) +
                          ",\"usuarios\":" + to_string(usuarios.size()) +
                          ",\"prestamos\":" + to_string(prestamos.size()) + "}";
            res.set_content(json, "application/json");
        });

        // 2. GET Materiales
        svr.Get("/api/materiales", [&](const httplib::Request&, httplib::Response& res) {
            auto materiales = catalogo.obtenerTodos();
            string json = "[";
            for (size_t i = 0; i < materiales.size(); ++i) {
                if (i > 0) json += ",";
                json += "{\"id\":\"" + materiales[i]->getCodigo() + 
                        "\",\"tipo\":\"" + materiales[i]->getTipo() + 
                        "\",\"titulo\":\"" + materiales[i]->getTitulo() + 
                        "\",\"disp\":" + to_string(materiales[i]->getCantidadDisponible()) + 
                        ",\"total\":" + to_string(materiales[i]->getCantidadTotal()) + 
                        ",\"autor\":\"-\"}";
            }
            json += "]";
            res.set_content(json, "application/json");
        });

        // 3. POST Materiales
        svr.Post("/api/materiales", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                string tipo = req.get_param_value("tipo");
                string codigo = req.get_param_value("codigo");
                string titulo = req.get_param_value("titulo");
                int cantidad = req.has_param("cantidad") ? stoi(req.get_param_value("cantidad")) : 1;

                srand(time(NULL));
                for(int i=0; i<cantidad; i++){
                    string codeSuffix = "-" + to_string(1000 + rand() % 9000);
                    string codigoFinal = (cantidad > 1) ? (codigo + codeSuffix) : codigo;
                    
                    if (tipo == "Libro") {
                        string autor = req.get_param_value("autor");
                        int pags = stoi(req.get_param_value("paginas"));
                        catalogo.agregar(make_unique<Libro>(codigoFinal, titulo, 1, 1, autor, pags));
                    } else if (tipo == "Revista") {
                        int ed = stoi(req.get_param_value("edicion"));
                        string mes = req.get_param_value("mes");
                        catalogo.agregar(make_unique<Revista>(codigoFinal, titulo, 1, 1, ed, mes));
                    } else if (tipo == "Tesis") {
                        string tesista = req.get_param_value("tesista");
                        string carrera = req.get_param_value("carrera");
                        int anio = stoi(req.get_param_value("anio"));
                        catalogo.agregar(make_unique<Tesis>(codigoFinal, titulo, 1, 1, tesista, carrera, anio));
                    }
                }
                guardarDatos();
                historial.registrar("MATERIAL", "Registrado: " + codigo + " - " + titulo);
                res.set_content("Material Registrado", "text/plain");
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 4. GET Usuarios
        svr.Get("/api/usuarios", [&](const httplib::Request&, httplib::Response& res) {
            string json = "[";
            for (size_t i = 0; i < usuarios.size(); ++i) {
                if (i > 0) json += ",";
                json += "{\"dni\":\"" + usuarios[i]->getDni() + 
                        "\",\"codigo\":\"" + usuarios[i]->getCodigoEstudiante() + 
                        "\",\"nombre\":\"" + usuarios[i]->getNombre() + 
                        "\",\"email\":\"" + usuarios[i]->getEmail() + "\"}";
            }
            json += "]";
            res.set_content(json, "application/json");
        });

        // 5. POST Usuarios
        svr.Post("/api/usuarios", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                string dni = req.get_param_value("dni");
                string codigo = req.get_param_value("codigo");
                string nombres = req.get_param_value("nombres");
                string apellidos = req.get_param_value("apellidos");
                string correo = req.get_param_value("correo");

                if (existeDni(dni) || existeCodigoEstudiante(codigo)) {
                    res.status = 400; res.set_content("DNI o Codigo duplicado", "text/plain"); return;
                }

                usuarios.push_back(make_unique<Usuario>(dni, codigo, nombres + " " + apellidos, correo, ""));
                guardarDatos();
                historial.registrar("USUARIO", "Registrado: " + dni + " - " + nombres + " " + apellidos);
                res.set_content("Usuario Registrado", "text/plain");
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 6. GET Prestamos
        svr.Get("/api/prestamos", [&](const httplib::Request&, httplib::Response& res) {
            string json = "[";
            for (size_t i = 0; i < prestamos.size(); ++i) {
                if (i > 0) json += ",";
                json += "{\"dni\":\"" + prestamos[i].getDniUsuario() + 
                        "\",\"codigo_mat\":\"" + prestamos[i].getCodigoMaterial() + 
                        "\",\"fecha\":\"" + prestamos[i].getFechaPrestamo().aTexto() + 
                        "\",\"estado\":\"" + (prestamos[i].estaActivo() ? "Activo" : "Devuelto") + "\"}";
            }
            json += "]";
            res.set_content(json, "application/json");
        });

        // 7. POST Prestamo
        svr.Post("/api/prestamos", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                string dni = req.get_param_value("dni");
                string codigo = req.get_param_value("codigo_material");
                string telefono = req.has_param("telefono") ? req.get_param_value("telefono") : "";
                int dias = req.has_param("dias") ? stoi(req.get_param_value("dias")) : 2;

                if (dias < 2) dias = 2;
                if (dias > 4) dias = 4;

                Usuario* usu = encontrarUsuario(dni);
                if (!usu) { res.status = 404; res.set_content("Usuario no existe", "text/plain"); return; }
                
                if (usu->getSemanasPenalidad() > 0) { res.status = 403; res.set_content("Usuario bloqueado por penalidad de " + to_string(usu->getSemanasPenalidad()) + " semanas.", "text/plain"); return; }

                MaterialBibliografico* mat = encontrarMaterial(codigo);
                if (!mat) { res.status = 404; res.set_content("Material no existe", "text/plain"); return; }

                if (contarPrestamosActivos(dni) >= 3) { res.status = 400; res.set_content("Limite de prestamos alcanzado", "text/plain"); return; }
                if (tienePrestamoDeMaterial(dni, codigo)) { res.status = 400; res.set_content("Ya tiene este material prestado", "text/plain"); return; }

                mat->prestar();
                prestamos.emplace_back(dni, codigo, dias);
                guardarDatos();

                if (!telefono.empty()) {
                    string mensaje = "📚 *Biblioteca UCSM - Confirmación de Préstamo*\n";
                    mensaje += "Hola " + usu->getNombre() + ", se ha registrado exitosamente el préstamo del ejemplar *" + mat->getTitulo() + "* (Cód: " + codigo + ").\n";
                    mensaje += "Tienes *" + to_string(dias) + "* días para devolverlo.\n\n";
                    mensaje += "⚠️ *Nota:* Un día antes del vencimiento te enviaremos un recordatorio. Si no devuelves el libro a tiempo, se te penalizará con 1 semana sin préstamos por cada día de retraso.";
                    enviarWhatsAppSimulado(telefono, mensaje);
                }

                historial.registrar("PRESTAMO", "DNI:" + dni + " Material:" + codigo);
                res.set_content("Prestamo Registrado exitosamente", "text/plain");
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 8. GET Prestamo Info
        svr.Get("/api/prestamo_info", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                if (!req.has_param("codigo_material")) { res.status = 400; res.set_content("Falta codigo_material", "text/plain"); return; }
                string codigo = req.get_param_value("codigo_material");
                
                Prestamo* pActivo = nullptr;
                for (auto& p : prestamos) {
                    if (p.getCodigoMaterial() == codigo && p.estaActivo()) {
                        pActivo = &p; break;
                    }
                }
                
                if (!pActivo) { res.status = 404; res.set_content("No hay prestamo activo para este material", "text/plain"); return; }
                
                Usuario* usu = encontrarUsuario(pActivo->getDniUsuario());
                if (!usu) { res.status = 404; res.set_content("Usuario no encontrado", "text/plain"); return; }

                string json = "{\"dni\":\"" + usu->getDni() + "\",\"nombre\":\"" + usu->getNombre() + "\"}";
                res.set_content(json, "application/json");
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 9. POST Devolucion
        svr.Post("/api/devoluciones", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                string codigo = req.get_param_value("codigo_material");
                
                Prestamo* pActivo = nullptr;
                for (auto& p : prestamos) {
                    if (p.getCodigoMaterial() == codigo && p.estaActivo()) {
                        pActivo = &p; break;
                    }
                }
                
                if (!pActivo) { res.status = 404; res.set_content("Este material no se encuentra prestado actualmente.", "text/plain"); return; }

                MaterialBibliografico* mat = encontrarMaterial(codigo);
                if (mat) mat->devolver();

                Usuario* usu = encontrarUsuario(pActivo->getDniUsuario());
                
                pActivo->devolver();
                
                string mensajeExtra = "";
                int diasRetraso = pActivo->getFechaDevEsperada().diasHasta(pActivo->getFechaDevReal());
                if (diasRetraso > 0 && usu) {
                    usu->setSemanasPenalidad(usu->getSemanasPenalidad() + diasRetraso);
                    mensajeExtra = " ALERTA: Retraso de " + to_string(diasRetraso) + " dias. Alumno penalizado con " + to_string(diasRetraso) + " semanas de suspension.";
                }

                guardarDatos();
                historial.registrar("DEVOLUCION", "Material:" + codigo + mensajeExtra);
                res.set_content("Devolucion Registrada." + mensajeExtra, "text/plain");
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 9. DELETE Materiales
        svr.Delete("/api/materiales", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                string codigo = req.get_param_value("codigo");
                if (materialTienePrestamosActivos(codigo)) {
                    res.status = 400; res.set_content("No se puede eliminar: tiene prestamos activos", "text/plain"); return;
                }
                if (catalogo.eliminar([&codigo](const MaterialBibliografico& m) { return m.getCodigo() == codigo; })) {
                    guardarDatos();
                    res.set_content("Material Eliminado", "text/plain");
                } else {
                    res.status = 404; res.set_content("Material no encontrado", "text/plain");
                }
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 10. DELETE Usuarios
        svr.Delete("/api/usuarios", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                string dni = req.get_param_value("dni");
                if (usuarioTienePrestamosActivos(dni)) {
                    res.status = 400; res.set_content("No se puede eliminar: tiene prestamos activos", "text/plain"); return;
                }
                auto it = remove_if(usuarios.begin(), usuarios.end(), [&dni](const unique_ptr<Usuario>& u) {
                    return u->getDni() == dni;
                });
                if (it != usuarios.end()) {
                    usuarios.erase(it, usuarios.end());
                    guardarDatos();
                    res.set_content("Usuario Eliminado", "text/plain");
                } else {
                    res.status = 404; res.set_content("Usuario no encontrado", "text/plain");
                }
            } catch (const exception& e) {
                res.status = 500; res.set_content(e.what(), "text/plain");
            }
        });

        // 11. GET RENIEC - Proxy para consulta de DNI via CODART API (github.com/CodigoArtico)
        // Token gratuito obtenido en https://api-codart.cgrt.org
        const string CODART_TOKEN = "PEGAR_TU_TOKEN_AQUI";

        svr.Get("/api/reniec", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                if (!req.has_param("dni")) {
                    res.status = 400;
                    res.set_content("{\"error\":\"Falta parametro dni\"}", "application/json");
                    return;
                }
                string dni = req.get_param_value("dni");

                if (dni.size() != 8 || !all_of(dni.begin(), dni.end(), ::isdigit)) {
                    res.status = 400;
                    res.set_content("{\"error\":\"DNI debe tener exactamente 8 digitos\"}", "application/json");
                    return;
                }

                string cmd = "curl -s -m 10 "
                    "-H 'Content-Type: application/json' "
                    "-H 'Authorization: Bearer " + CODART_TOKEN + "' "
                    "'https://api-codart.cgrt.org/api/v1/consultas/reniec/dni/" + dni + "' 2>/dev/null";
                FILE* pipe = popen(cmd.c_str(), "r");
                if (!pipe) {
                    res.status = 500;
                    res.set_content("{\"error\":\"Error interno del servidor\"}", "application/json");
                    return;
                }

                string resultado;
                char buffer[256];
                while (fgets(buffer, sizeof(buffer), pipe)) {
                    resultado += buffer;
                }
                int exitCode = pclose(pipe);

                if (exitCode != 0 || resultado.empty()) {
                    res.status = 502;
                    res.set_content("{\"error\":\"No se pudo conectar con RENIEC\"}", "application/json");
                    return;
                }

                // CODART devuelve: {"success":true,"data":{"first_name":"...","first_last_name":"...","second_last_name":"...",...}}
                // Mapeamos a formato compatible con el frontend: {nombres, apellidoPaterno, apellidoMaterno}
                auto extraerCampo = [](const string& json, const string& key) -> string {
                    string buscar = "\"" + key + "\":\"";
                    size_t pos = json.find(buscar);
                    if (pos == string::npos) return "";
                    pos += buscar.size();
                    size_t fin = json.find("\"", pos);
                    if (fin == string::npos) return "";
                    return json.substr(pos, fin - pos);
                };

                if (resultado.find("\"success\":true") != string::npos ||
                    resultado.find("\"success\": true") != string::npos) {
                    string firstName = extraerCampo(resultado, "first_name");
                    string firstLast = extraerCampo(resultado, "first_last_name");
                    string secondLast = extraerCampo(resultado, "second_last_name");
                    string fullName = extraerCampo(resultado, "full_name");

                    string respuesta = "{\"nombres\":\"" + (firstName.empty() ? fullName : firstName) + "\","
                        "\"apellidoPaterno\":\"" + firstLast + "\","
                        "\"apellidoMaterno\":\"" + secondLast + "\","
                        "\"nombre\":\"" + fullName + "\"}";

                    res.set_content(respuesta, "application/json");
                } else {
                    res.status = 404;
                    res.set_content("{\"error\":\"DNI no encontrado\"}", "application/json");
                }
            } catch (const exception& e) {
                res.status = 500;
                res.set_content("{\"error\":\"" + string(e.what()) + "\"}", "application/json");
            }
        });

        cout << "Iniciando Servidor Interfaz Grafica (GUI) UCSM en http://localhost:8080...\n";
        
        #ifdef _WIN32
            system("start msedge --app=http://localhost:8080 || start chrome --app=http://localhost:8080 || start http://localhost:8080");
        #elif __APPLE__
            system("open -na 'Google Chrome' --args --app=http://localhost:8080 || open http://localhost:8080");
        #else
            system("xdg-open http://localhost:8080");
        #endif

        svr.listen("localhost", 8080);
    }
};

// ============================================================================
// SECCION 15: FUNCION MAIN// ============================================================================
// FUNCIONES DE UTILIDAD (Simulación de WhatsApp)
// ============================================================================
void enviarWhatsAppSimulado(const string& telefono, const string& mensaje) {
    ofstream out("whatsapp_enviados.log", ios::app);
    if(out.is_open()) {
        out << "=======================================\n";
        out << "FECHA: " << Fecha::hoy().aTexto() << "\n";
        out << "WHATSAPP A: " << telefono << "\n";
        out << "MENSAJE:\n" << mensaje << "\n";
        out << "=======================================\n\n";
        out.close();
    }
}

int main() {
    try {
        SistemaLibreria sistema;
        sistema.iniciarServidorGUI();
    } catch (const exception& e) {
        cerr << "\n  ✖ ERROR FATAL: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
