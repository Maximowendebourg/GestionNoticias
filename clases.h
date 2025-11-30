
#include<iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

// ===================== FECHA =====================


// ===================== PERSONA =====================
class persona {
private:
    string nombre_persona;
    int    dni_persona;

public:
    persona();
    persona(string, int);

    string getnombre_persona();
    int    getdni_persona();

    void setnombre_persona(string);
    void setdni_persona(int);
};

class autor : public persona {
private:
    string medio;

public:
    autor();
    autor(string, int, string);

    string getmedio();
    void   setmedio(string);
    void registrarautor(string, int, string);
};

// ===================== USUARIO (LECTOR) =====================
class usuario : public persona {
private:
    int edad;

public:
    usuario();
    usuario(string, int, int);

    int  getedad_usuario();
    void setedad_usuario(int);
    void registrarusuario(string, int, int);
};

// ===================== COMENTARIO =====================
class comentario {
private:
    double id;
    string texto;
    long lector_dni; // dni del lector que hizo el comentario

public:
    comentario(double, string, long);

    double getid();
    long getDniLector();
    string gettexto();

    void settexto(string);
    void setid(double);
};

// ===================== NOTICIA =====================
class noticia {
private:
    int    id;
    string titulo;
    string detalle;
    int anio;
    int mes;
    int dia;
    long autor_dni;                            // dni del autor de la noticia
    vector<comentario> lista_comentarios;   // comentarios de la noticia

public:
    noticia(int, string, string, int,int,int, long);

    int getid();
    string gettitulo();
    string getdetalle();
    int   getanio();
    int   getmes();
    int   getdia();
    long getAutorDni();
    vector<comentario>&  getlista_comentarios();

    void setid(int);
    void settitulo(string);
    void setdetalle(string);
    void setanio(int);
    void setmes(int);
    void setdia(int);

    void agregar_comentario(comentario);
    void limpiar_comentarios();
};

// ===================== SISTEMA =====================
class Sistema {
private:
    vector<autor>   autores;
    vector<usuario> lectores;
    vector<noticia> noticias;

    int    nextNoticiaId;
    double nextComentarioId;

    
    autor*   buscarAutorPorDni(long);
    usuario* buscarLectorPorDni(long);
    noticia* buscarNoticiaPorId(int);

public:
    Sistema();

    // Altas
    void registrarAutor(autor);
    void registrarLector(usuario);

    // Casos de uso
    int    publicarNoticia(long , string , string , int,int,int);
    double agregarComentario(int idNoticia, long dniLector, string texto);

    // Consultas
    vector<noticia> listarNoticiasPorAnio(int anio);
    vector<noticia> listarNoticiasPorMes(int anio, int mes);
    vector<noticia> listarNoticiasPorAutor(long dniAutor);

    void mostrarNoticiasAutor(long dniAutor);

    void mostrarNoticiaConComentarios(int id);
    // Persistencia (solo guardado por ahora)
    
    void guardarDatos();




};

