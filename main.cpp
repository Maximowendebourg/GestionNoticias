#include "clases.h"
#include <iostream>
using namespace std;

int main(){
    int respuesta = 0;
    Sistema sistema;
    bool ejecutando= true;
   

    // Bucle principal del menu: se repite hasta que el usuario elija salir (8)
    while (ejecutando) {
        cout << "\nSistema de Gestion de Noticias " << endl;
        cout << "Seleccione una opcion: " << endl;
        cout << "1. Registrar Autor " << endl;
        cout << "2. Registrar Lector " << endl;
        cout << "3. Publicar Noticia " << endl;
        cout << "4. Agregar Comentario a Noticia " << endl;
        cout << "5. Listar noticias por anio " << endl;
        cout << "6. Listar noticias por mes " << endl;
        cout<<"7. Mostrar Noticia con Comentarios"<<endl;
        cout << "8. Mostrar noticias publicadas por un determinado autor" << endl;
        cout << "9. Salir y guardar datos " << endl;

        cout << "Ingrese su opcion: ";
        cin >> respuesta;
        while (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Por favor ingrese un numero: ";
            cin >> respuesta;
        }

        if (respuesta == 1) {
            int dni_autor;
            string nombre_autor;
            string medio_autor;

            cout << "Ingrese DNI del autor: ";
            cin >> dni_autor;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> dni_autor;
            }

            cout << "Ingrese nombre del autor: ";
            cin.ignore();
            getline(cin, nombre_autor);

            cout << "Ingrese el medio del autor: ";
            getline(cin, medio_autor);

            autor nuevoAutor(nombre_autor, dni_autor, medio_autor);
            sistema.registrarAutor(nuevoAutor);
            cout << "Autor registrado correctamente." << endl;

        } else if (respuesta == 2) {
            int dni_lector;
            string nombre_lector;
            int edad_lector;

            cout << "Ingrese DNI del lector: ";
            cin >> dni_lector;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> dni_lector;
            }

            cout << "Ingrese nombre del lector: ";
            cin.ignore();
            getline(cin, nombre_lector);

            cout << "Ingrese la edad del lector: ";
            cin >> edad_lector;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> edad_lector;
            }

            usuario nuevoLector(nombre_lector, dni_lector, edad_lector);
            sistema.registrarLector(nuevoLector);
            cout << "Lector registrado correctamente." << endl;

        } else if (respuesta == 3) {
            int dni_autor;
            string titulo_noticia;
            string detalle_noticia;
            int anio_noticia;
            int mes_noticia;
            int dia_noticia;

            cout << "Ingrese DNI del autor: ";
            cin >> dni_autor;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> dni_autor;
            }

            cout << "Ingrese titulo de la noticia: ";
            cin.ignore(); // Limpiar el buffer antes de getline
            getline(cin, titulo_noticia);

            cout << "Ingrese detalle de la noticia: ";
            getline(cin, detalle_noticia);

            cout << "Ingrese anio de la noticia: ";
            cin >> anio_noticia;
            while (cin.fail() || anio_noticia < 1900) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un anio valido: ";
                cin >> anio_noticia;
            }

            cout << "Ingrese mes de la noticia (1-12): ";
            cin >> mes_noticia;
            while (cin.fail() || mes_noticia < 1 || mes_noticia > 12) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un mes valido (1-12): ";
                cin >> mes_noticia;
            }

            cout << "Ingrese dia de la noticia (1-31): ";
            cin >> dia_noticia;
            while (cin.fail() || dia_noticia < 1 || dia_noticia > 31) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un dia valido (1-31): ";
                cin >> dia_noticia;
            }

            int id_noticia = sistema.publicarNoticia(dni_autor, titulo_noticia, detalle_noticia, anio_noticia, mes_noticia, dia_noticia);
            if (id_noticia != -1) {
                cout << "Noticia publicada exitosamente con ID: " << id_noticia << endl;
            }

        } else if (respuesta == 4) {
            int id_noticia;
            long dni_lector;
            string texto_comentario;

            cout << "Ingrese ID de la noticia: ";
            cin >> id_noticia;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> id_noticia;
            }

            cout << "Ingrese DNI del lector: ";
            cin >> dni_lector;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> dni_lector;
            }

            cout << "Ingrese texto del comentario: ";
            cin.ignore(); // Limpiar el buffer antes de getline
            getline(cin, texto_comentario);

            double id_comentario = sistema.agregarComentario(id_noticia, dni_lector, texto_comentario);
            if (id_comentario != -1.0) {
                cout << "Comentario agregado exitosamente con ID: " << id_comentario << endl;
            }

        } else if (respuesta == 5) {
            int anio_consulta;
            cout << "Ingrese anio para listar noticias: ";
            cin >> anio_consulta;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> anio_consulta;
            }

            vector<noticia> noticiasPorAnio = sistema.listarNoticiasPorAnio(anio_consulta);
            cout << "Noticias del anio " << anio_consulta << ":" << endl;
            if (noticiasPorAnio.empty())
            {
                cout<<"No hay noticias para este anio."<<endl;
            }
            
            for (auto& n : noticiasPorAnio) {
                cout << "- [" << n.getid() << "] " << n.gettitulo() << endl;
            }

        } else if (respuesta == 6) {
            int anio_consulta, mes_consulta;
            cout << "Ingrese anio: ";
            cin >> anio_consulta;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un numero: ";
                cin >> anio_consulta;
            }
            cout << "Ingrese mes (1-12): ";
            cin >> mes_consulta;
            while (cin.fail() || mes_consulta < 1 || mes_consulta > 12) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Por favor ingrese un mes valido: ";
                cin >> mes_consulta;
            }

            vector<noticia> noticiasPorMes = sistema.listarNoticiasPorMes(anio_consulta, mes_consulta);
            cout << "Noticias de " << mes_consulta << "/" << anio_consulta << ":" << endl;
            if (noticiasPorMes.empty())
            {
                cout << "No hay noticias para este mes y anio." << endl;
                
            }else
            {
                for (auto& n : noticiasPorMes) {
                cout << "- [" << n.getid() << "] " << n.gettitulo() << endl;

            }
            }
            
            
            
        
        } else if (respuesta == 7) {
            int id_noticia;
            cout << "Ingrese ID de la noticia a mostrar: ";
            cin >> id_noticia;
            sistema.mostrarNoticiaConComentarios(id_noticia);

        }else if (respuesta==8)
        {
            long dni_autor;
            cout << "Ingrese DNI del autor para mostrar sus noticias: ";
            cin >> dni_autor;
            sistema.mostrarNoticiasAutor(dni_autor);
        } else if (respuesta == 9) {
    
            sistema.guardarDatos();  // Llamada a la funcion de guardado de datos
    
            cout << "Datos guardados. Gracias por usar el sistema. ¡Hasta luego!" << endl;
    
            ejecutando= false;

        }
    }

    return 0;
}
    
    
    




