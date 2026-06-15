# Sistema de Gestion de Biblioteca Universitaria

Sistema integral de gestion bibliotecaria desarrollado en C++17 con interfaz web, como proyecto final del curso **Lenguajes de Programacion II** de la Escuela Profesional de Ingenieria de Sistemas, Universidad Catolica de Santa Maria (UCSM), Arequipa, Peru.

## Descripcion

Aplicacion cliente-servidor que permite administrar materiales bibliograficos (libros, tesis, revistas), usuarios y prestamos de una biblioteca universitaria. El backend esta implementado completamente en C++17 utilizando la biblioteca httplib.h como servidor HTTP, mientras que el frontend es una interfaz web moderna servida estaticamente.

## Funcionalidades

- Registro y gestion de materiales bibliograficos (libros, tesis, revistas)
- Registro de usuarios con validacion de DNI via API RENIEC
- Registro de prestamos con seleccion de fechas mediante calendario
- Devolucion de materiales con calculo automatico de multas (S/. 1.50 por dia de retraso)
- Escaner de codigos de barras para DNI y libros (CODE_128, PDF_417, EAN_13)
- Panel de analitica con graficas interactivas (Chart.js)
- Busqueda en tiempo real de materiales y usuarios
- API REST completa con 9 endpoints

## Tecnologias

| Componente | Tecnologia |
|---|---|
| Backend | C++17 |
| Servidor HTTP | httplib.h (single-header) |
| Frontend | HTML5, CSS3, JavaScript |
| Persistencia | Archivos CSV |
| Graficas | Chart.js |
| Escaner de codigos | html5-qrcode v2.3.8 |
| Consulta DNI | API RENIEC (apis.net.pe) |
| Animacion de fondo | particles.js |

## Requisitos

- Compilador C++17 (clang++ >= 5.0 o g++ >= 7.0)
- Navegador web moderno
- Conexion a Internet (para consulta RENIEC y bibliotecas CDN)
- curl instalado en el sistema

## Compilacion y Ejecucion

### macOS / Linux

```bash
clang++ -std=c++17 -O2 -o SistemaLibreria_GUI_Mac main.cpp -lpthread
./SistemaLibreria_GUI_Mac
```

### Windows (Recomendado)

Para la máxima comodidad del usuario final en Windows, el proyecto ya incluye el ejecutable compilado (`SistemaLibreria.exe`) y un script de inicio rápido.

Solo es necesario dar doble clic en el archivo:
```bash
IniciarBiblioteca.bat
```
Este archivo iniciará el servidor backend automáticamente en segundo plano y abrirá su navegador por defecto en `http://localhost:8080`.

## Estructura del Proyecto

```
SistemaLibreria_GUI/
├── main.cpp              # Servidor C++ (~2700 lineas, toda la logica de negocio)
├── httplib.h             # Biblioteca HTTP single-header
├── materiales.csv        # Base de datos de materiales (110 registros)
├── usuarios.csv          # Base de datos de usuarios (35 registros)
├── prestamos.csv         # Base de datos de prestamos (55 registros)
├── public/
│   └── index.html        # Interfaz web completa (~1200 lineas)
├── manual/               # Manual de usuario en LaTeX
│   ├── main.tex
│   ├── style.cls
│   ├── content/
│   │   ├── portada.tex
│   │   ├── participacion.tex
│   │   ├── texto.tex
│   │   ├── bibliografia.tex
│   │   └── anexos.tex
│   └── img/
└── README.md
```

## API REST

| Metodo | Endpoint | Descripcion |
|---|---|---|
| GET | `/api/materiales` | Listar todos los materiales |
| POST | `/api/materiales` | Registrar nuevo material |
| DELETE | `/api/materiales/:id` | Eliminar material |
| GET | `/api/usuarios` | Listar todos los usuarios |
| POST | `/api/usuarios` | Registrar nuevo usuario |
| GET | `/api/prestamos` | Listar todos los prestamos |
| POST | `/api/prestamos` | Registrar nuevo prestamo |
| POST | `/api/devolver` | Registrar devolucion |
| GET | `/api/reniec?dni=X` | Consultar DNI en RENIEC |

## Datos Precargados

El sistema incluye datos de demostracion:

- **110 materiales**: 100 libros academicos cubriendo las 18+ escuelas profesionales de UCSM, 5 tesis y 5 revistas
- **35 usuarios**: Estudiantes con DNI, codigos UCSM y correos @ucsm.edu.pe
- **55 prestamos**: 10 activos, 45 devueltos, 2 con multa, distribuidos entre mayo y junio 2026

## Conceptos de POO Implementados

El proyecto implementa de forma integral los conceptos del silabo de Lenguajes de Programacion II:

- Abstraccion y encapsulamiento (modificadores de acceso)
- Herencia publica, protegida y privada
- Polimorfismo con funciones virtuales y binding dinamico
- Clases abstractas e interfaces (IMostrable, ISerializable, IPrestable)
- Templates de clase (Inventario\<T\>) y funciones
- Sobrecarga de operadores (==, <, <=, >, +, <<)
- Funciones y clases amigas (friend)
- Miembros estaticos
- Smart pointers (unique_ptr, sin new/delete manual)
- Method chaining (autoreferencia con *this)
- Jerarquia de excepciones personalizada (7 tipos)
- Principios SOLID

## Arquitectura de Clases

```
std::exception
└── ExcepcionSistema
    ├── MaterialNoEncontrado
    ├── SinStock
    ├── CodigoDuplicado
    ├── EntradaInvalida
    ├── UsuarioNoEncontrado
    ├── LimitePrestamos
    └── ArchivoError

IMostrable (interface)
ISerializable (interface)
IPrestable (interface)
└── MaterialBibliografico (abstract)
    ├── Libro
    ├── Tesis
    └── Revista

Inventario<T> (template)
GestorArchivos
Fecha
Validador
Utilidades
Usuario
Prestamo
RegistroAuditoria (protected Fecha, friend Auditor)
HistorialAccesos (private vector<RegistroAuditoria>)
Auditor
SistemaLibreria
```

## Autores

- Coila Canaza, Jeffrey Benjamin
- Cruz Ticlla, Gian Carlos
- Medina Barrios, Gustavo David
- Montes Yato, Mauricio Gonzalo
- Raymundiz Zambrano, Jorge

## Curso

Lenguajes de Programacion II - Escuela Profesional de Ingenieria de Sistemas
Universidad Catolica de Santa Maria, Arequipa, Peru - 2026

Catedratico: Diego Alonso Iquira Becerra
