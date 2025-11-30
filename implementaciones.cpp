#include "clases.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

persona::persona(){}
persona::persona(string _nombre, int _dni) {
    nombre_persona =_nombre;
    dni_persona    = _dni;
}
string persona::getnombre_persona() {
    return nombre_persona;
}
int persona::getdni_persona() {
    return dni_persona;
}
void persona::setnombre_persona(string _nombre) {
    nombre_persona = _nombre;
}
void persona::setdni_persona(int _dni) {
    dni_persona = _dni;
}

//Autor clase
autor::autor() : persona() {}
autor::autor(string _nombre, int _dni, string _medio) : persona(_nombre, _dni) {
    medio = _medio;
}
string autor::getmedio() {
    return medio;
}
void autor::setmedio(string _medio) {
    medio = _medio;
}
void autor::registrarautor(string _nombre,int _dni, string _medio){
    cout<<"Ingrese nombre del autor: ";
    cin>>_nombre;
    setnombre_persona(_nombre);
    cout<<"Ingrese DNI del autor: ";
    cin>>_dni;
    setdni_persona(_dni);
    cout<<"Ingrese medio del autor: ";
    cin>>_medio;
    setmedio(_medio);
}

//Usuario clase
usuario::usuario() : persona() {}
usuario::usuario(string _nombre, int _dni, int _edad) : persona(_nombre,_dni){
    edad = _edad;
}
int usuario::getedad_usuario() {
    return edad;
}
void usuario::setedad_usuario(int _edad) {
    edad = _edad;
}
void usuario::registrarusuario(string _nombre,int _dni, int _edad){
    cout<<"Ingrese nombre del lector: ";
    cin>>_nombre;
    setnombre_persona(_nombre);
    cout<<"Ingrese DNI del lector: ";
    cin>>_dni;
    setdni_persona(_dni);
    cout<<"Ingrese edad del lector: ";
    cin>>_edad;
    setedad_usuario(_edad);
}

// clase comentario
comentario::comentario(double _id, string _texto, long _dni_lector) {
    id = _id;
    texto = _texto;
    lector_dni = _dni_lector;
}
double comentario::getid() {
    return id;
}
long comentario::getDniLector() {
    return lector_dni;
}
string comentario::gettexto() {
    return texto;
}
void comentario::settexto(string _texto) {
    texto = _texto;
}
void comentario::setid(double _id) {
    id = _id;
}

//clase noticia
noticia::noticia(int _id, string _titulo, string _detalle, int _anio, int _mes, int _dia, long _autor_dni)
        : id(_id), titulo(_titulo), detalle(_detalle),
            anio(_anio), mes(_mes), dia(_dia), autor_dni(_autor_dni){}
    
int noticia::getid() {
    return id;
}
string noticia::gettitulo() {
    return titulo;
}
string noticia::getdetalle() {
    return detalle;
}
int noticia::getanio() {
    return anio;
}
int noticia::getmes() {
    return mes;
}
int noticia::getdia() {
    return dia;
}
long noticia::getAutorDni() {
    return autor_dni;
}
vector<comentario>& noticia::getlista_comentarios() {
    return lista_comentarios;
}
void noticia::setid(int _id) {
    id = _id;
}
void noticia::settitulo(string _titulo) {
    titulo = _titulo;
}
void noticia::setdetalle(string _detalle) {
    detalle = _detalle;
}
void noticia::setanio(int _anio) {
    anio = _anio;
}
void noticia::setmes(int _mes) {
    mes = _mes;
}
void noticia::setdia(int _dia) {
    dia = _dia;
}
void noticia::agregar_comentario(comentario _comentario) {
    lista_comentarios.push_back(_comentario);
}
void noticia::limpiar_comentarios() {
    lista_comentarios.clear();
}

// clase sistema
Sistema::Sistema() : nextNoticiaId(1), nextComentarioId(1.0) {} 

void Sistema::registrarAutor(autor _autor) {
    autores.push_back(_autor);
}


void Sistema::registrarLector(usuario _lector) {
    lectores.push_back(_lector);
}


autor* Sistema::buscarAutorPorDni(long dni) {
    for (auto& a : autores) {
        if (a.getdni_persona() == dni) {
            return &a;
        }
    }
    return nullptr;
}


usuario* Sistema::buscarLectorPorDni(long dni){
    for (auto& u : lectores) {
        if (u.getdni_persona() == dni) {
            return &u;
        }
    }
    return nullptr;
}

noticia* Sistema::buscarNoticiaPorId(int id) {
    for (auto& n : noticias) {
        if (n.getid() == id) {
            return &n;
        }
    }
    return nullptr;
}

int Sistema::publicarNoticia(long dniAutor, string titulo, string detalle, int anio, int mes, int dia) {
    autor* autorPtr = buscarAutorPorDni(dniAutor);
    if (autorPtr == nullptr) {
        cout << "Autor con DNI " << dniAutor << " no encontrado." << endl;
        cout<<"Noticia no publicada. Solo personas registradas como Autor pueden publicar noticias."<<endl;
        return -1; // Indicar error
    }

    noticia nuevaNoticia(nextNoticiaId, titulo, detalle, anio, mes, dia, dniAutor);
    noticias.push_back(nuevaNoticia);
    return nextNoticiaId++;
}

double Sistema::agregarComentario(int idNoticia, long dniLector, string texto) {
    noticia* noticiaPtr = buscarNoticiaPorId(idNoticia);
    if (noticiaPtr == nullptr) {
        cout << "Noticia con ID " << idNoticia << " no encontrada." << endl;
        return -1.0;
    }

    usuario* lectorPtr = buscarLectorPorDni(dniLector);
    if (lectorPtr == nullptr) {
        cout << "Lector con DNI " << dniLector << " no encontrado. Solo los usuarios registrados pueden realizar comentarios." << endl;
        return -1.0;
    }

    // construir comentario con id, texto y dni del lector
    comentario nuevoComentario(nextComentarioId, texto, dniLector);
    noticiaPtr->agregar_comentario(nuevoComentario);

    return nextComentarioId++;
}

vector<noticia> Sistema::listarNoticiasPorAnio(int anio) {
    vector<noticia> resultado;
    for (auto& n : noticias) {
        if (n.getanio() == anio) {
            resultado.push_back(n);
        }
    }
    return resultado;
}
vector<noticia> Sistema::listarNoticiasPorMes(int anio, int mes) {
    vector<noticia> resultado;
    for (auto& n : noticias) {
        if (n.getanio() == anio && n.getmes() == mes) {
            resultado.push_back(n);
        }
    }
    return resultado;
}
vector<noticia> Sistema::listarNoticiasPorAutor(long dniAutor) {
    vector<noticia> resultado;
    for (auto& n : noticias) {
        if (n.getAutorDni() == dniAutor) {
            resultado.push_back(n);
        }
    }
    
    return resultado;
}

void Sistema::mostrarNoticiasAutor(long dniAutor) {
    autor* autorPtr = buscarAutorPorDni(dniAutor);
    if (autorPtr == nullptr) {
        cout << "Autor con DNI " << dniAutor << " no encontrado." << endl;
        return;
    }

    vector<noticia> noticiasDelAutor = listarNoticiasPorAutor(dniAutor);
    cout << "Noticias del autor " << autorPtr->getnombre_persona() << " (DNI: " << dniAutor << "):" << endl;
    if (noticiasDelAutor.empty()) {
        cout << "No hay noticias publicadas por este autor." << endl;
    } else {
        for (auto& n : noticiasDelAutor) {
            cout << "- [" << n.getid() << "] " << n.gettitulo() << endl;
        }
    }
}


void Sistema::mostrarNoticiaConComentarios(int id) {
    noticia* noticiaPtr = buscarNoticiaPorId(id);
    if (noticiaPtr == nullptr) {
        cout << "Noticia con ID " << id << " no encontrada." << endl;
        return;
    }

    cout << "Noticia ID: " << noticiaPtr->getid() << endl;
    cout << "Titulo: " << noticiaPtr->gettitulo() << endl;
    cout << "Detalle: " << noticiaPtr->getdetalle() << endl;
    cout << "Fecha: " << noticiaPtr->getdia() << "/" << noticiaPtr->getmes() << "/" << noticiaPtr->getanio() << endl;
    // buscar autor por dni para mostrar nombre
    autor* autorPtr = buscarAutorPorDni(noticiaPtr->getAutorDni());
    if (autorPtr != nullptr) {
        cout << "Autor: " << autorPtr->getnombre_persona() << endl;
    } else {
        cout << "Autor DNI: " << noticiaPtr->getAutorDni() << " (no registrado)" << endl;
    }

    cout << "Comentarios:" << endl;
    for (auto& comentario : noticiaPtr->getlista_comentarios()) {
        long dniLector = comentario.getDniLector();
        usuario* lectorPtr2 = buscarLectorPorDni(dniLector);
        string nombreLector = (lectorPtr2 != nullptr) ? lectorPtr2->getnombre_persona() : string("DNI ") + to_string(dniLector) + " (no registrado)";
        cout << "- [" << comentario.getid() << "] "
             << nombreLector << ": "
             << comentario.gettexto() << endl;
    }
}


 void Sistema::guardarDatos() {
    ofstream archivoAutores("autores.txt");
    for (auto& a : autores) {
        archivoAutores <<"Dni: " <<a.getdni_persona() << endl 
                       << "Nombre: " << a.getnombre_persona() << endl 
                       << "Medio: "<<a.getmedio() << "\n";
    }
    archivoAutores.close();

    ofstream archivoLectores("lectores.txt");
    for (auto& u : lectores) {
        archivoLectores <<"Dni: "<< u.getdni_persona() << endl
                        <<"Nombre: "<< u.getnombre_persona() << endl
                        << "Edad: " <<u.getedad_usuario() << "\n";
    }
    archivoLectores.close();

    ofstream archivoNoticias("noticias.txt");
    for (auto& n : noticias) {
        archivoNoticias << "Id: "<< n.getid() <<endl
                        <<"Titulo: "<< n.gettitulo() <<endl
                        << "Detale: "<< n.getdetalle() << endl
                        << "Anio: " <<n.getanio() << endl
                        << "Mes: "<< n.getmes() <<endl
                        <<"Dia: "<< n.getdia() << endl
                        << "Autor: "<<n.getAutorDni() << endl;

        // Guardar comentarios de esa noticia
        for (auto& c : n.getlista_comentarios()) {
            archivoNoticias << "    Comentario:" << c.getid() 
                            << "," << c.getDniLector() 
                            << "," << c.gettexto() << "\n";
        }
    }
    archivoNoticias.close();

    cout << " Datos guardados en archivos de texto." << endl;
 }
  