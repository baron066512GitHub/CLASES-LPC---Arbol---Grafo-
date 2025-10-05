#ifndef ARBOLBIN_H
#define ARBOLBIN_H
#include <iostream>
#include "nodoArbolBin.h"
#include "lista.h"

using namespace std;

template <class Element>
class ArbolBin{
    private:
        NodoAB<Element> *nodoRaiz;
        int peso;

        NodoAB<Element>* copiarNodos(NodoAB<Element> *arbol);
        void destruirNodos(NodoAB<Element> *arbol);
        void preorden(Lista<Element>& lista, NodoAB<Element> *arbol);
        void postorden(Lista<Element>& lista, NodoAB<Element> *arbol);
        void inorden(Lista<Element>& lista, NodoAB<Element> *arbol);
        int calcularPeso(NodoAB<Element>* nodo);
        void imprimirNodo(NodoAB<Element>* nodo, string prefijo, bool esUltimo) const ;

    public:
        ArbolBin();
        ArbolBin(Element e, ArbolBin<Element> a1, ArbolBin<Element> a2);
        ArbolBin(const ArbolBin<Element>& arbol);
        ~ArbolBin();
        void copiar(const ArbolBin<Element>& arbol);
        bool esNulo();
        Element getRaiz();
        int getPeso();
        ArbolBin<Element> getHijoIzquierdo();
        ArbolBin<Element> getHijoDerecho();
        void setHijoIzq(ArbolBin<Element> arbol);
        void setHijoDer(ArbolBin<Element> arbol);
        Lista<Element> preorden();
        Lista<Element> postorden();
        Lista<Element> inorden();
        ArbolBin<Element>& operator=(ArbolBin<Element> tree);
        bool operator==(const ArbolBin<Element>& tree) const;
        bool operator!=(const ArbolBin<Element>& tree) const;
        void imprimir();
        
};

template <class Element>
ArbolBin<Element>::ArbolBin(){
    this->nodoRaiz = NULL;
    this->peso = 0;
}

template <class Element>
ArbolBin<Element>::ArbolBin(Element e, ArbolBin<Element> a1, ArbolBin<Element> a2) {
    this->nodoRaiz = new NodoAB<Element>();
    this->nodoRaiz->setInfo(e);
    
    // Asignar hijos usando copia profunda
    if (a1.nodoRaiz != NULL) {
        NodoAB<Element>* hijoIzq = copiarNodos(a1.nodoRaiz);
        this->nodoRaiz->setHijoIzq(hijoIzq);
    }
    
    if (a2.nodoRaiz != NULL) {
        NodoAB<Element>* hijoDer = copiarNodos(a2.nodoRaiz);
        this->nodoRaiz->setHijoDer(hijoDer);
    }
    
    // Calcular peso correctamente
    this->peso = 1 + calcularPeso(this->nodoRaiz->getHijoIzq()) + calcularPeso(this->nodoRaiz->getHijoDer());
}

template <class Element>
ArbolBin<Element>::ArbolBin(const ArbolBin<Element>& arbol){
    this->nodoRaiz = copiarNodos(arbol.nodoRaiz);
    this->peso = arbol.peso;
}

template <class Element>
ArbolBin<Element>::~ArbolBin(){
    destruirNodos(this->nodoRaiz);
    this->nodoRaiz = NULL;
    this->peso = 0;
}

template <class Element>
NodoAB<Element>* ArbolBin<Element>::copiarNodos(NodoAB<Element> *arbol)
{

    NodoAB<Element> *ptr = NULL;

    if(arbol != NULL )
    {

        ptr = new(NodoAB<Element>);
        ptr->setInfo(arbol->getInfo());

        if( arbol->getHijoIzq() != NULL )
        {
            ptr->setHijoIzq( copiarNodos( arbol->getHijoIzq() ) );
        }

        if( arbol->getHijoDer() != NULL )
        {
            ptr->setHijoDer( copiarNodos( arbol->getHijoDer() ) );
        }

    }

    return ptr;
}


template <class Element>
void ArbolBin<Element>::destruirNodos(NodoAB<Element> *arbol){
    if(arbol != NULL){
        destruirNodos(arbol->getHijoIzq());
        destruirNodos(arbol->getHijoDer());
        delete arbol;
    }
}


template <class Element>
void ArbolBin<Element>::copiar(const ArbolBin<Element>& arbol){
    destruirNodos(this->nodoRaiz);
    this->nodoRaiz = copiarNodos(arbol.nodoRaiz);
    this->peso = arbol.peso;
}

template <class Element>
bool ArbolBin<Element>::esNulo(){
    return (peso == 0);
}

template <class Element>
Element ArbolBin<Element>::getRaiz(){
    if(this->peso == 0){
        return Element();
    }else{
        return this->nodoRaiz->getInfo();
    }
}

template <class Element>
int ArbolBin<Element>::getPeso(){
    return this->peso;
}

template <class Element>
ArbolBin<Element> ArbolBin<Element>::getHijoIzquierdo(){
    ArbolBin<Element> arbol;
    Lista<Element> aux;

    arbol.nodoRaiz = copiarNodos(this->nodoRaiz->getHijoIzq());
    aux = arbol.preorden();

    arbol.peso = aux.getLength();

    return arbol;
}

template <class Element>
ArbolBin<Element> ArbolBin<Element>::getHijoDerecho(){
    ArbolBin<Element> arbol;
    Lista<Element> aux;

    arbol.nodoRaiz = copiarNodos(this->nodoRaiz->getHijoDer());
    aux = arbol.preorden();

    arbol.peso = aux.getLength();

    return arbol;
}

template <class Element>
void ArbolBin<Element>::setHijoIzq(ArbolBin<Element> arbol) {
    if (this->nodoRaiz == NULL) {
        return; // No se puede asignar hijo a un árbol vacío
    }
    
    // Hacer una copia profunda del árbol recibido
    NodoAB<Element>* nuevoHijo = copiarNodos(arbol.nodoRaiz);
    
    // Asignar el nuevo hijo izquierdo
    this->nodoRaiz->setHijoIzq(nuevoHijo);
    
    // Recalcular el peso total del árbol
    this->peso = 1 + calcularPeso(this->nodoRaiz->getHijoIzq()) + calcularPeso(this->nodoRaiz->getHijoDer());
}

template <class Element>
void ArbolBin<Element>::setHijoDer(ArbolBin<Element> arbol) {
    if (this->nodoRaiz == NULL) {
        return; // No se puede asignar hijo a un árbol vacío
    }
    
    // Hacer una copia profunda del árbol recibido
    NodoAB<Element>* nuevoHijo = copiarNodos(arbol.nodoRaiz);
    
    // Asignar el nuevo hijo derecho
    this->nodoRaiz->setHijoDer(nuevoHijo);
    
    // Recalcular el peso total del árbol
    this->peso = 1 + calcularPeso(this->nodoRaiz->getHijoIzq()) + calcularPeso(this->nodoRaiz->getHijoDer());
}

template<class Element>
Lista<Element> ArbolBin<Element>::preorden(){
    Lista<Element> lista;
    preorden(lista, this->nodoRaiz);
    return lista;
}

template<class Element>
Lista<Element> ArbolBin<Element>::postorden(){
    Lista<Element> lista;
    postorden(lista, this->nodoRaiz);
    return lista;
}

template<class Element>
Lista<Element> ArbolBin<Element>::inorden(){
    Lista<Element> lista;
    inorden(lista, this->nodoRaiz);
    return lista;
}

template<class Element>
void ArbolBin<Element>::preorden(Lista<Element>& lista, NodoAB<Element> *arbol){
    if (arbol != NULL){
        lista.insertar(arbol->getInfo(), lista.getLength());
        preorden(lista, arbol->getHijoIzq());
        preorden(lista, arbol->getHijoDer());
    }     
}

template<class Element>
void ArbolBin<Element>::postorden(Lista<Element>& lista, NodoAB<Element> *arbol){
    if (arbol != NULL){
        preorden(lista, arbol->getHijoIzq());
        preorden(lista, arbol->getHijoDer());
        lista.insertar(arbol->getInfo(), lista.getLength());
    }     
}

template<class Element>
void ArbolBin<Element>::inorden(Lista<Element>& lista, NodoAB<Element> *arbol){
    if (arbol != NULL){
        preorden(lista, arbol->getHijoIzq());
        lista.insertar(arbol->getInfo(), lista.getLength());
        preorden(lista, arbol->getHijoDer());
    }     
}

template <class Element>
ArbolBin<Element>& ArbolBin<Element>::operator=(ArbolBin<Element> tree){
    swap( this->nodoRaiz , tree.nodoRaiz );
    swap( this->peso , tree.peso );

    return *this;
}

template <class Element>
bool ArbolBin<Element>::operator==(const ArbolBin<Element>& tree) const{
    return ( ( this->preorden() == tree.preorden() )&&( this->inorden() == tree.inorden() ) );
}

template <class Element>
bool ArbolBin<Element>::operator!=(const ArbolBin<Element>& tree) const{
    return !( *this == tree );
}

template <class Element>
int ArbolBin<Element>::calcularPeso(NodoAB<Element>* nodo) {
    if (nodo == NULL) {
        return 0;
    }
    
    // Peso = 1 (nodo actual) + peso hijo izquierdo + peso hijo derecho
    return 1 + calcularPeso(nodo->getHijoIzq()) + calcularPeso(nodo->getHijoDer());
}


template <class Element>
ostream& operator<<(ostream& out,  ArbolBin<Element>& arbol) {
    // Se obtiene una lista con los elementos del árbol en inorden.
    // Es necesario que el método inorden() sea const para poder llamarlo desde aquí.
    Lista<Element> lista = arbol.inorden();
    
    // Se imprime la lista resultante en el flujo de salida.
    // Esto asume que la clase Lista<Element> también tiene sobrecargado el operador<<.
    out << lista; 
    
    return out;
}

template <class Element>
void ArbolBin<Element>::imprimir() {
    imprimirNodo(this->nodoRaiz, "", true);
}

template <class Element>
void ArbolBin<Element>::imprimirNodo(NodoAB<Element>* nodo, string prefijo, bool esUltimo) const {
    if (nodo == NULL) {
        return;
    }

    // Imprimir el prefijo y el nodo actual
    cout << prefijo;
    if (esUltimo) {
        cout << "└── ";
    } else {
        cout << "├── ";
    }
    cout << nodo->getInfo() << endl;

    // Preparar el prefijo para los hijos
    string nuevoPrefijo = prefijo + (esUltimo ? "    " : "│   ");

    // Determinar si el hijo derecho es el último para el formato
    bool esUltimoHijo = (nodo->getHijoDer() == NULL);

    // Imprimir el hijo izquierdo
    imprimirNodo(nodo->getHijoIzq(), nuevoPrefijo, esUltimoHijo);

    // Imprimir el hijo derecho
    imprimirNodo(nodo->getHijoDer(), nuevoPrefijo, true);
}
#endif