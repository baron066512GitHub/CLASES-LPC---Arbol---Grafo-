#include <iostream>
#include <string>
using namespace std;

#include <fstream>
#include "nodoVertice.h"
#include "nodoArco.h"
#include "grafo.h"


void leerArbol(Grafo<char>& g);
bool arbolBicolor(Grafo<char>& g);

int main() {
    Grafo<char> grafo;
    leerArbol(grafo);

    if (arbolBicolor(grafo)) {
        cout << "El grafo es bicolor." << endl;
    } else {
        cout << "El grafo NO es bicolor." << endl;
    }
    grafo.mostrarGrafo();
    return 0;
}


void leerArbol(Grafo<char>& g) {
    char v, w;
    while (cin >> v >> w) {
        if (g.getVecinos(v).esVacia()) g.agregarVertice(v);
        if (g.getVecinos(w).esVacia()) g.agregarVertice(w);
        g.agregarArcoBidireccional(v, w, 1); // peso arbitrario
    }
}



bool arbolBicolor(Grafo<char>& g) {
 map<char, int> color; // 0: no asignado, 1: rojo, 2: azul
    Cola<char> cola;

    NodoVertice<char>* nodo = g.getPrimerNodo();
    while (nodo != NULL) {
        char inicio = nodo->getInfo();
        if (color[inicio] == 0) {
            color[inicio] = 1;
            cola.encolar(inicio);

            while (!cola.esVacia()) {
                char actual = cola.getFrente();
                cola.desencolar();

                Lista<char> vecinos = g.getVecinos(actual);
                while (!vecinos.esVacia()) {
                    char vecino = vecinos.consultar(0);
                    if (color[vecino] == 0) {
                        color[vecino] = (color[actual] == 1) ? 2 : 1;
                        cola.encolar(vecino);
                    } else if (color[vecino] == color[actual]) {
                        return false; // conflicto de color
                    }
                    vecinos.eliminar(0);
                }
            }
        }
        nodo = nodo->getNext();
    }

    return true;
}



/*cout << "=== EJEMPLO DE GRAFO CON NODOVERTICE Y NODOARCO ===" << endl;
    
    // 1. CREAR VÉRTICES (CIUDADES)
    cout << "\n1. Creando vertices (ciudades):" << endl;
    
    // Crear vértices representando ciudades
    NodoVertice<string>* bogota = new NodoVertice<string>("Bogota", NULL, NULL);
    NodoVertice<string>* medellin = new NodoVertice<string>("Medellin", NULL, NULL);
    NodoVertice<string>* cali = new NodoVertice<string>("Cali", NULL, NULL);
    NodoVertice<string>* barranquilla = new NodoVertice<string>("Barranquilla", NULL, NULL);
    
    cout << "Vertices creados: " 
         << bogota->getInfo() << ", " 
         << medellin->getInfo() << ", " 
         << cali->getInfo() << ", " 
         << barranquilla->getInfo() << endl;
    
    // 2. CREAR ARCOS (CONEXIONES ENTRE CIUDADES)
    cout << "\n2. Creando arcos (conexiones con peso):" << endl;
    
    // Bogota -> Medellin (peso: 250 km)
    NodoArco<string>* bogotaMedellin = new NodoArco<string>(250.0f, medellin, NULL);
    // Bogota -> Cali (peso: 300 km)
    NodoArco<string>* bogotaCali = new NodoArco<string>(300.0f, cali, NULL);
    
    // Medellin -> Cali (peso: 200 km)
    NodoArco<string>* medellinCali = new NodoArco<string>(200.0f, cali, NULL);
    // Medellin -> Barranquilla (peso: 450 km)
    NodoArco<string>* medellinBarranquilla = new NodoArco<string>(450.0f, barranquilla, NULL);
    
    // Cali -> Barranquilla (peso: 600 km)
    NodoArco<string>* caliBarranquilla = new NodoArco<string>(600.0f, barranquilla, NULL);
    
    cout << "Arcos creados con sus pesos:" << endl;
    cout << "Bogota-Medellin: " << bogotaMedellin->getPeso() << " km" << endl;
    cout << "Bogota-Cali: " << bogotaCali->getPeso() << " km" << endl;
    cout << "Medellin-Cali: " << medellinCali->getPeso() << " km" << endl;
    cout << "Medellin-Barranquilla: " << medellinBarranquilla->getPeso() << " km" << endl;
    cout << "Cali-Barranquilla: " << caliBarranquilla->getPeso() << " km" << endl;
    
    // 3. CONSTRUIR LISTAS DE ADYACENCIA
    cout << "\n3. Construyendo listas de adyacencia:" << endl;
    
    // Lista de adyacencia de Bogota: Bogota -> Medellin -> Cali
    bogota->setListaAdy(bogotaMedellin);
    bogotaMedellin->setNext(bogotaCali);
    
    // Lista de adyacencia de Medellin: Medellin -> Cali -> Barranquilla
    medellin->setListaAdy(medellinCali);
    medellinCali->setNext(medellinBarranquilla);
    
    // Lista de adyacencia de Cali: Cali -> Barranquilla
    cali->setListaAdy(caliBarranquilla);
    
    // 4. RECORRER Y MOSTRAR EL GRAFO
    cout << "\n4. Recorriendo el grafo:" << endl;
    
    // Recorrer desde Bogota
    cout << "\nDesde " << bogota->getInfo() << " se puede ir a:" << endl;
    NodoArco<string>* arcoActual = bogota->getListaAdy();
    while (arcoActual != NULL) {
        cout << "  - " << arcoActual->getInfo()->getInfo() 
             << " (distancia: " << arcoActual->getPeso() << " km)" << endl;
        arcoActual = arcoActual->getNext();
    }
    
    // Recorrer desde Medellin
    cout << "\nDesde " << medellin->getInfo() << " se puede ir a:" << endl;
    arcoActual = medellin->getListaAdy();
    while (arcoActual != NULL) {
        cout << "  - " << arcoActual->getInfo()->getInfo() 
             << " (distancia: " << arcoActual->getPeso() << " km)" << endl;
        arcoActual = arcoActual->getNext();
    }
    
    // Recorrer desde Cali
    cout << "\nDesde " << cali->getInfo() << " se puede ir a:" << endl;
    arcoActual = cali->getListaAdy();
    while (arcoActual != NULL) {
        cout << "  - " << arcoActual->getInfo()->getInfo() 
             << " (distancia: " << arcoActual->getPeso() << " km)" << endl;
        arcoActual = arcoActual->getNext();
    }
    
    // 5. MODIFICAR DATOS (EJEMPLO DE SETTERS)
    cout << "\n5. Modificando datos:" << endl;
    
    // Cambiar el peso de una conexión
    cout << "Peso original Bogota-Cali: " << bogotaCali->getPeso() << " km" << endl;
    bogotaCali->setPeso(320.5f); // Nueva carretera más larga
    cout << "Nuevo peso Bogota-Cali: " << bogotaCali->getPeso() << " km" << endl;
    
    // Cambiar información de un vértice
    cout << "Nombre original: " << barranquilla->getInfo() << endl;
    barranquilla->setInfo("Barranquilla - Capital Atlantica");
    cout << "Nuevo nombre: " << barranquilla->getInfo() << endl;
    
    // 6. LIMPIEZA DE MEMORIA
    cout << "\n6. Liberando memoria..." << endl;
    
    // Liberar arcos
    delete bogotaMedellin;
    delete bogotaCali;
    delete medellinCali;
    delete medellinBarranquilla;
    delete caliBarranquilla;
    
    // Liberar vértices
    delete bogota;
    delete medellin;
    delete cali;
    delete barranquilla;
    
    cout << "Memoria liberada correctamente." << endl;
    */