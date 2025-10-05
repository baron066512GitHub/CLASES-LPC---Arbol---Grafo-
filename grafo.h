#ifndef GRAFO_H
#define GRAFO_H
#include "nodoArco.h"
#include "nodoVertice.h"
#include "lista.h"
#include "cola.h"
#include <vector>
#include <map>

using namespace std;

template <class Element>
class Grafo{
    private:
        NodoVertice<Element> *primerNodo;
        int nVertices, mArcos;

        void DFS(Grafo<Element>& g, Lista<Element>& result, std::map<Element, bool>& visitados, Element v);

    public:
        Grafo();
        Grafo(const Grafo<Element>& g ); 
        ~Grafo();
        void agregarVertice(Element e);
        void agregarArco(Element v, Element w, float peso);
        NodoVertice<Element>* getPrimerNodo();
        int getNVertices();
        int getMArcos();
        void setPrimerNodo(NodoVertice<Element>* primerNodo);
        void setNVertices(int n);
        void setMArcos(int m);
        Lista<Element> getVertices();
        Lista<Lista<Element> > getArcos();
        float getCostoArco(Element v, Element w);
        Lista<Element> getVecinos(Element e);     // para grafo no dirigido
        Lista<Element> getSucesores(Element e);   // para grafo dirigido
        Lista<Element> getPredecesores(Element e); // para grafo dirigido
        void eliminarVertice(Element e);
        void mostrarGrafo();
        void eliminarArco(Element v, Element w);
        void eliminarArcoBidireccional(Element v, Element w);
        Lista<Element> DFS(Grafo<Element>& g, Element e);
        void agregarArcoBidireccional(Element v, Element w, int peso);
        Lista<Element> BFS(Grafo<Element>& g, Element inicio);

};

template <class Element>
Grafo<Element>::Grafo(){
    this->primerNodo = NULL;
    this->nVertices = 0;
    this->mArcos = 0;
}

template <class Element>
Grafo<Element>::Grafo(const Grafo<Element>& g) {
    this->primerNodo = NULL;
    this->nVertices = 0;
    this->mArcos = 0;

    // Mapeo para encontrar el nuevo nodo correspondiente a cada elemento
    map<Element, NodoVertice<Element>*> mapa;

    // Paso 1: Copiar vértices
    NodoVertice<Element>* actual = g.primerNodo;
    NodoVertice<Element>* ultimo = NULL;

    while (actual != NULL) {
        NodoVertice<Element>* nuevo = new NodoVertice<Element>(actual->getInfo(), NULL, NULL);
        mapa[actual->getInfo()] = nuevo;

        if (this->primerNodo == NULL)
            this->primerNodo = nuevo;
        else
            ultimo->setNext(nuevo);

        ultimo = nuevo;
        this->nVertices++;
        actual = actual->getNext();
    }

    // Paso 2: Copiar arcos
    actual = g.primerNodo;
    while (actual != NULL) {
        NodoArco<Element>* arco = actual->getListaAdy();
        NodoVertice<Element>* origen = mapa[actual->getInfo()];
        NodoArco<Element>* nuevaLista = NULL;

        while (arco != NULL) {
            Element destinoElem = arco->getInfo()->getInfo();
            NodoVertice<Element>* destino = mapa[destinoElem];
            float peso = arco->getPeso();

            NodoArco<Element>* nuevoArco = new NodoArco<Element>(peso, destino, NULL);
            nuevoArco->setNext(nuevaLista);
            nuevaLista = nuevoArco;

            this->mArcos++;
            arco = arco->getNext();
        }

        origen->setListaAdy(nuevaLista);
        actual = actual->getNext();
    }
}

template <class Element>
Grafo<Element>::~Grafo() {
    NodoVertice<Element>* actualVertice = primerNodo;

    while (actualVertice != NULL) {
        NodoArco<Element>* actualArco = actualVertice->getListaAdy();

        // Liberar todos los arcos del vértice actual
        while (actualArco != NULL) {
            NodoArco<Element>* tempArco = actualArco;
            actualArco = actualArco->getNext();
            delete tempArco;
        }

        // Liberar el vértice actual
        NodoVertice<Element>* tempVertice = actualVertice;
        actualVertice = actualVertice->getNext();
        delete tempVertice;
    }

    primerNodo = NULL;
    nVertices = 0;
    mArcos = 0;
}

template <class Element>
void Grafo<Element>::agregarVertice(Element e) {
    NodoVertice<Element>* nuevo = new NodoVertice<Element>(e, NULL, NULL);

    if (this->primerNodo == NULL) {
        // Si el grafo está vacío, el nuevo vértice será el primero
        this->primerNodo = nuevo;
    } else {
        // Recorrer hasta el último vértice
        NodoVertice<Element>* actual = this->primerNodo;
        while (actual->getNext() != NULL) {
            actual = actual->getNext();
        }
        actual->setNext(nuevo);
    }

    this->nVertices++;
}

template <class Element>
void Grafo<Element>::agregarArco(Element v, Element w, float peso) {
    NodoVertice<Element>* origen = NULL;
    NodoVertice<Element>* destino = NULL;

    // Buscar los vértices v y w
    NodoVertice<Element>* actual = this->primerNodo;
    while (actual != NULL) {
        if (actual->getInfo() == v)
            origen = actual;
        if (actual->getInfo() == w)
            destino = actual;
        actual = actual->getNext();
    }

    // Solo agregar el arco si ambos vértices existen
    if (origen != NULL && destino != NULL) {
        NodoArco<Element>* nuevoArco = new NodoArco<Element>(peso, destino, NULL);

        if (origen->getListaAdy() == NULL) {
            // Si no hay lista de adyacencia, este será el primer arco
            origen->setListaAdy(nuevoArco);
        } else {
            // Insertar al final de la lista de adyacencia
            NodoArco<Element>* actualArco = origen->getListaAdy();
            while (actualArco->getNext() != NULL) {
                actualArco = actualArco->getNext();
            }
            actualArco->setNext(nuevoArco);
        }

        this->mArcos++;
    }
}

template <class Element>
NodoVertice<Element>* Grafo<Element>::getPrimerNodo(){
    return this->primerNodo;
}

template <class Element>
int Grafo<Element>::getNVertices(){
    return this->nVertices;
}

template <class Element>
int Grafo<Element>::getMArcos(){
    return this->mArcos;
}

template <class Element>
void Grafo<Element>::setPrimerNodo(NodoVertice<Element>* primerNodo) {
    this->primerNodo = primerNodo;
}

template <class Element>
void Grafo<Element>::setNVertices(int n) {
    this->nVertices = n;
}

template <class Element>
void Grafo<Element>::setMArcos(int m) {
    this->mArcos = m;
}

template <class Element>
Lista<Element> Grafo<Element>::getVertices(){
    Lista<Element> lista;
    NodoVertice<Element>* actual = this->primerNodo;

    while (actual != NULL) {
        lista.insertarUltimo(actual->getInfo());
        actual = actual->getNext();
    }

    return lista;
}

template <class Element>
Lista<Lista<Element> > Grafo<Element>::getArcos() {
    Lista<Lista<Element> > listaArcos;
    NodoVertice<Element>* actualVertice = this->primerNodo;

    while (actualVertice != NULL) {
        Element origen = actualVertice->getInfo();
        NodoArco<Element>* actualArco = actualVertice->getListaAdy();

        while (actualArco != NULL) {
            Element destino = actualArco->getInfo()->getInfo();
            float peso = actualArco->getPeso();

            // Crear sublista con origen, destino y peso
            Lista<Element> arco;
            arco.insertar(origen, arco.getLength());
            arco.insertar(destino, arco.getLength());
            arco.insertar(static_cast<Element>(peso), arco.getLength());    // Cast si Element no es float

            listaArcos.insertar(arco, listaArcos.getLength());
            actualArco = actualArco->getNext();
        }

        actualVertice = actualVertice->getNext();
    }

    return listaArcos;
}

template <class Element>
float Grafo<Element>::getCostoArco(Element v, Element w) {
    NodoVertice<Element>* origen = NULL;
    NodoArco<Element>* arco = NULL;
    float costo = -1;

    // Buscar el vértice origen
    NodoVertice<Element>* actual = this->primerNodo;
    while (actual != NULL) {
        if (actual->getInfo() == v){
            origen = actual;
        }
        actual = actual->getNext();
    }

    // Si se encontró el vértice origen, buscar el arco hacia destino
    if (origen != NULL) {
        arco = origen->getListaAdy();
        while (arco != NULL) {
            if (arco->getInfo()->getInfo() == w){
                costo = arco->getPeso();
            }
            arco = arco->getNext();
        }
    }
    // Retorna -1 si no hay arco o si v = w
    return costo;
}

template <class Element>
Lista<Element> Grafo<Element>::getVecinos(Element e) {
    Lista<Element> vecinos;
    NodoVertice<Element>* origen = NULL;

    // Buscar el vértice e
    NodoVertice<Element>* actual = this->primerNodo;
    while (actual != NULL) {
        if (actual->getInfo() == e)
            origen = actual;
        actual = actual->getNext();
    }

    // Si se encuentra el vértice, recorrer su lista de adyacencia
    if (origen != NULL) {
        NodoArco<Element>* arco = origen->getListaAdy();
        while (arco != NULL) {
            vecinos.insertar(arco->getInfo()->getInfo(), vecinos.getLength());
            arco = arco->getNext();
        }
    }

    return vecinos;
}

template <class Element>
Lista<Element> Grafo<Element>::getSucesores(Element e) {
    Lista<Element> sucesores;
    NodoVertice<Element>* origen = NULL;

    // Buscar el vértice e
    NodoVertice<Element>* actual = this->primerNodo;
    while (actual != NULL) {
        if (actual->getInfo() == e)
            origen = actual;
        actual = actual->getNext();
    }

    // Si se encuentra el vértice, recorrer su lista de adyacencia
    if (origen != NULL) {
        NodoArco<Element>* arco = origen->getListaAdy();
        while (arco != NULL) {
            sucesores.insertar(arco->getInfo()->getInfo(), sucesores.getLength());
            arco = arco->getNext();
        }
    }

    return sucesores;
}

template <class Element>
Lista<Element> Grafo<Element>::getPredecesores(Element e){
    Lista<Element> predecesores;
    NodoVertice<Element>* actualVertice = this->primerNodo;

    // Recorrer todos los vértices del grafo
    while (actualVertice != NULL) {
        NodoArco<Element>* arco = actualVertice->getListaAdy();

        // Recorrer la lista de adyacencia de cada vértice
        while (arco != NULL) {
            if (arco->getInfo()->getInfo() == e) {
                predecesores.insertar(actualVertice->getInfo(), predecesores.getLength());
            }
            arco = arco->getNext();
        }

        actualVertice = actualVertice->getNext();
    }

    return predecesores;
}

template <class Element>
void Grafo<Element>::eliminarVertice(Element e){
    NodoVertice<Element>* anterior = NULL;
    NodoVertice<Element>* actual = this->primerNodo;
    NodoVertice<Element>* verticeAEliminar = NULL;

    // Paso 1: localizar el vértice e
    while (actual != NULL) {
        if (actual->getInfo() == e)
            verticeAEliminar = actual;
        else
            anterior = actual;

        actual = actual->getNext();
    }

    // Paso 2: eliminar arcos de vuelta desde los destinos
    if (verticeAEliminar != NULL) {
        NodoArco<Element>* arco = verticeAEliminar->getListaAdy();
        while (arco != NULL) {
            Element destino = arco->getInfo()->getInfo();

            // Buscar el vértice destino
            NodoVertice<Element>* v = this->primerNodo;
            while (v != NULL) {
                if (v->getInfo() == destino) {
                    // Eliminar arco que apunta de destino hacia e
                    NodoArco<Element>* a = v->getListaAdy();
                    NodoArco<Element>* previo = NULL;

                    while (a != NULL) {
                        if (a->getInfo()->getInfo() == e) {
                            if (previo == NULL)
                                v->setListaAdy(a->getNext());
                            else
                                previo->setNext(a->getNext());

                            delete a;
                            this->mArcos--;
                            break; // solo uno por vértice destino
                        } else {
                            previo = a;
                            a = a->getNext();
                        }
                    }
                }
                v = v->getNext();
            }

            arco = arco->getNext();
        }

        // Paso 3: eliminar arcos salientes desde e
        NodoArco<Element>* arcoSaliente = verticeAEliminar->getListaAdy();
        while (arcoSaliente != NULL) {
            NodoArco<Element>* temp = arcoSaliente;
            arcoSaliente = arcoSaliente->getNext();
            delete temp;
            this->mArcos--;
        }

        // Paso 4: eliminar el vértice e
        if (this->primerNodo == verticeAEliminar) {
            this->primerNodo = verticeAEliminar->getNext();
        } else if (anterior != NULL) {
            anterior->setNext(verticeAEliminar->getNext());
        }

        delete verticeAEliminar;
        this->nVertices--;
    }

    // Paso 5: eliminar arcos entrantes hacia e (por si queda alguno)
    NodoVertice<Element>* v = this->primerNodo;
    while (v != NULL) {
        NodoArco<Element>* arco = v->getListaAdy();
        NodoArco<Element>* previo = NULL;

        while (arco != NULL) {
            if (arco->getInfo()->getInfo() == e) {
                if (previo == NULL)
                    v->setListaAdy(arco->getNext());
                else
                    previo->setNext(arco->getNext());

                NodoArco<Element>* temp = arco;
                arco = arco->getNext();
                delete temp;
                this->mArcos--;
            } else {
                previo = arco;
                arco = arco->getNext();
            }
        }

        v = v->getNext();
    }
}

template <class Element>
void Grafo<Element>::mostrarGrafo(){
    NodoVertice<Element>* v = this->primerNodo;

    std::cout << "=== Estructura del Grafo ===" << std::endl;

    while (v != NULL) {
        std::cout << "[" << v->getInfo() << "] -> ";

        NodoArco<Element>* arco = v->getListaAdy();
        if (arco == NULL) {
            std::cout << "NULL";
        } else {
            while (arco != NULL) {
                std::cout << "[" << arco->getInfo()->getInfo()
                          << " | peso: " << arco->getPeso() << "] -> ";
                arco = arco->getNext();
            }
            std::cout << "NULL";
        }

        std::cout << std::endl;
        v = v->getNext();
    }

    std::cout << "============================" << std::endl;
}

template <class Element>
void Grafo<Element>::eliminarArco(Element v, Element w){
    NodoVertice<Element>* origen = this->primerNodo;

    while (origen != NULL) {
        if (origen->getInfo() == v) {
            NodoArco<Element>* arco = origen->getListaAdy();
            NodoArco<Element>* previo = NULL;

            while (arco != NULL) {
                if (arco->getInfo()->getInfo() == w) {
                    if (previo == NULL) {
                        origen->setListaAdy(arco->getNext());
                    } else {
                        previo->setNext(arco->getNext());
                    }

                    delete arco;
                    this->mArcos--;
                    arco = NULL; 
                } else {
                    previo = arco;
                    arco = arco->getNext();
                }
            }
        }

        origen = origen->getNext();
    }
}

template <class Element>
void Grafo<Element>::eliminarArcoBidireccional(Element v, Element w){
    // Eliminar de v a w
    this->eliminarArco(v, w);

    // Eliminar de w a v
    this->eliminarArco(w, v);
}

template <class Element>
Lista<Element> Grafo<Element>::DFS(Grafo<Element>& g, Element e) {
    Lista<Element> result;
    std::map<Element, bool> visitados;

    // Inicializar todos los vértices como no visitados
    NodoVertice<Element>* nodo = g.getPrimerNodo();
    while (nodo != NULL) {
        visitados[nodo->getInfo()] = false;
        nodo = nodo->getNext();
    }

    DFS(g, result, visitados, e);
    return result;
}

template <class Element>
void Grafo<Element>::DFS(Grafo<Element>& g, Lista<Element>& result, std::map<Element, bool>& visitados, Element v){
    visitados[v] = true;
    result.insertar(v, result.getLength());

    Lista<Element> vecinos = g.getVecinos(v);
    while (!vecinos.esVacia()) {
        Element vecino = vecinos.consultar(0);
        if (!visitados[vecino]) {
            DFS(g, result, visitados, vecino);
        }
        vecinos.eliminar(0);
    }
}

template <class Element>
void Grafo<Element>::agregarArcoBidireccional(Element v, Element w, int peso){
    this->agregarArco(v, w, peso); // arco de v → w
    this->agregarArco(w, v, peso); // arco de w → v
}

template <class Element>
Lista<Element> Grafo<Element>::BFS(Grafo<Element>& g, Element inicio){
    Lista<Element> resultado;
    Cola<Element> cola;
    std::map<Element, bool> visitados;

    // Inicializar todos los vértices como no visitados
    NodoVertice<Element>* nodo = g.getPrimerNodo();
    while (nodo != NULL) {
        visitados[nodo->getInfo()] = false;
        nodo = nodo->getNext();
    }

    // Comenzar desde el vértice de inicio
    visitados[inicio] = true;
    cola.encolar(inicio);

    while (!cola.esVacia()) {
        Element actual = cola.getFrente();
        cola.desencolar();
        resultado.insertar(actual, resultado.getLength());

        Lista<Element> vecinos = g.getVecinos(actual);
        while (!vecinos.esVacia()) {
            Element vecino = vecinos.consultar(0);
            if (!visitados[vecino]) {
                visitados[vecino] = true;
                cola.encolar(vecino);
            }
            vecinos.eliminar(0);
        }
    }

    return resultado;
}


#endif