#ifndef ARBOLN_H
#define ARBOLN_H
#include <iostream>
#include "nodoArbol.h"
#include "lista.h"

using namespace std;

template <class Element>
class ArbolN{
    private:
        NodoArbol<Element> *nodoRaiz;
        int peso;

        NodoArbol<Element>* copiarNodos(NodoArbol<Element> *arbol);
        void destruirNodos(NodoArbol<Element>* nodoRaiz);
        int calcularPeso(NodoArbol<Element>* nodo);
        void preorden(Lista<Element>& lista, NodoArbol<Element> *arbol);
        void postorden(Lista<Element>& lista, NodoArbol<Element> *arbol);
        void inorden(Lista<Element>& lista, NodoArbol<Element> *arbol);
        bool compararNodos(NodoArbol<Element>* nodo1, NodoArbol<Element>* nodo2) const;
        void imprimirNodo(NodoArbol<Element>* nodo, string prefijo, bool esUltimo) const;

        friend ostream& operator<<(ostream& os, const ArbolN<Element>& arbol) {
            if (arbol.nodoRaiz != NULL) {
                os << arbol.nodoRaiz->getInfo();
            } else {
                os << "NULL";
            }
            return os;
        }

    public:
        ArbolN();
        ArbolN(Element e, Lista<ArbolN<Element> > lista);
        ArbolN(const ArbolN<Element>& arbol);
        ~ArbolN();
        void copiar(const ArbolN<Element>& arbol); 
        bool esNulo();
        Element getRaiz();
        int getPeso();
        Lista<ArbolN<Element> > getHijos();
        void insertarSubarbol(ArbolN<Element> arbol);
        void eliminarSubarbol(int pos);
        Lista<Element> preorden();
        Lista<Element> postorden();
        Lista<Element> inorden();
        bool operator==(const ArbolN<Element>& otro) const;
        bool operator!=(const ArbolN<Element>& otro) const;
        ArbolN<Element>& operator=(ArbolN<Element> tree);
        void imprimir() const;
        
};

template <class Element>
ArbolN<Element>::ArbolN(){
    this->nodoRaiz = NULL;
    this->peso = 0;
}

template <class Element>
ArbolN<Element>::ArbolN(Element e, Lista<ArbolN<Element> > lista){
    this->nodoRaiz = new NodoArbol<Element>();
    this->nodoRaiz->setInfo(e);
    this->peso = 1;

    for (int i = 0; i < lista.getLength(); i++) {
        ArbolN<Element> hijo = lista.consultar(i);  
        this->insertarSubarbol(hijo);
    }
}

template <class Element>
ArbolN<Element>::ArbolN(const ArbolN<Element>& arbol){
    this->nodoRaiz = copiarNodos(arbol.nodoRaiz);
    this->peso = arbol.peso;
}

template <class Element>
ArbolN<Element>::~ArbolN() {
    destruirNodos(this->nodoRaiz);
    this->nodoRaiz = NULL;
    this->peso = 0;
}

template <class Element>
void ArbolN<Element>::copiar(const ArbolN<Element>& arbol ){
    destruirNodos(this->nodoRaiz);
    this->nodoRaiz = copiarNodos(arbol.nodoRaiz);
    this->peso = arbol.peso;
}

template <class Element>
void ArbolN<Element>::destruirNodos(NodoArbol<Element>* nodoRaiz) {
    if( nodoRaiz != NULL ){
        destruirNodos(nodoRaiz->getHijoIzq());
        destruirNodos(nodoRaiz->getHnoDer());
        delete nodoRaiz;
    }
}

template<class Element>
bool ArbolN<Element>::esNulo(){
    return this->peso == 0;
}

template <class Element>
Element ArbolN<Element>::getRaiz(){
    if(this->peso == 0){
        return Element();
    }else{
        return this->nodoRaiz->getInfo();
    }
}

template <class Element>
int ArbolN<Element>::getPeso(){
    return this->peso;
}

template <class Element>
NodoArbol<Element>* ArbolN<Element>::copiarNodos(NodoArbol<Element> *arbol){
    NodoArbol<Element> *nuevoNodo;

    if( arbol == NULL ){
        return NULL;
    }else{
        nuevoNodo = new NodoArbol<Element>;
        nuevoNodo->setInfo(arbol->getInfo());

        nuevoNodo->setHijoIzq(copiarNodos(arbol->getHijoIzq()));
        nuevoNodo->setHnoDer(copiarNodos(arbol->getHnoDer()));

        return nuevoNodo;
    }
}

template <class Element>
Lista<ArbolN<Element> > ArbolN<Element>::getHijos(){
    Lista<ArbolN<Element> > nuevaLista;
    
    if (this->nodoRaiz == NULL) {
        return nuevaLista;
    }

    NodoArbol<Element> *hijoActual = this->nodoRaiz->getHijoIzq();
    
    while( hijoActual != NULL ){
        ArbolN<Element> arbolHijo;
        
        // Crear una copia del subárbol completo
        arbolHijo.nodoRaiz = copiarNodos(hijoActual);
        
        // Calcular el peso del subárbol recursivamente
        arbolHijo.peso = calcularPeso(arbolHijo.nodoRaiz);
        
        nuevaLista.insertar(arbolHijo, nuevaLista.getLength());
        
        hijoActual = hijoActual->getHnoDer();
    }

    return nuevaLista;
}

template <class Element>
int ArbolN<Element>::calcularPeso(NodoArbol<Element>* nodo){
    if (nodo == NULL) {
        return 0;
    }
    
    int peso = 1;  // El nodo actual
    
    // Sumar peso de todos los hijos
    NodoArbol<Element>* hijo = nodo->getHijoIzq();
    while (hijo != NULL) {
        peso += calcularPeso(hijo);
        hijo = hijo->getHnoDer();
    }
    
    return peso;
}

template<class Element>
void ArbolN<Element>::insertarSubarbol(ArbolN<Element> arbol){
    NodoArbol<Element> *aux;

    if(this->nodoRaiz == NULL){
        this->nodoRaiz = copiarNodos(arbol.nodoRaiz);
        this->peso = arbol.peso;
    }else{
        if(this->nodoRaiz->getHijoIzq() == NULL){
            this->nodoRaiz->setHijoIzq(copiarNodos(arbol.nodoRaiz));
            this->peso = this->peso + arbol.peso;            
        }else{
            aux = this->nodoRaiz->getHijoIzq();
            while(aux->getHnoDer() != NULL){
                aux = aux->getHnoDer();
            }

            aux->setHnoDer(copiarNodos(arbol.nodoRaiz));
            this->peso = this->peso + arbol.peso;
        }
    }
}

template <class Element>
void ArbolN<Element>::eliminarSubarbol(int pos){
    NodoArbol<Element> *aux,*ant;

    aux = this->nodoRaiz->getHijoIzq();

    if( pos == 0 ){
        this->nodoRaiz->setHijoIzq(aux->getHnoDer());
    }else{
        for(int i = 0 ; i < pos ; i++ ){
            ant = aux;
            aux = aux->getHermanoDer();
        }

        ant->setHnoDer( aux->getHnoDer() );
    }

    aux->setHnoDer(NULL);
    destruirNodos(aux);
    this->peso--;
}

template<class Element>
Lista<Element> ArbolN<Element>::preorden(){
    Lista<Element> lista;
    preorden(lista, this->nodoRaiz);
    return lista;
}

template<class Element>
Lista<Element> ArbolN<Element>::postorden(){
    Lista<Element> lista;
    postorden(lista, this->nodoRaiz);
    return lista;
}

template<class Element>
Lista<Element> ArbolN<Element>::inorden(){
    Lista<Element> lista;
    inorden(lista, this->nodoRaiz);
    return lista;
}

template <class Element>
void ArbolN<Element>::preorden(Lista<Element>& lista, NodoArbol<Element> *arbol){
    if( arbol != NULL ){
        lista.insertar(arbol->getInfo(), lista.getLength());
        
        // Recorrer todos los hijos
        NodoArbol<Element>* hijo = arbol->getHijoIzq();
        while( hijo != NULL ){
            preorden(lista, hijo);
            hijo = hijo->getHnoDer();
        }
    }
}

template <class Element>
void ArbolN<Element>::postorden(Lista<Element>& lista, NodoArbol<Element> *arbol){
    if( arbol != NULL ){
        // Primero procesar todos los hijos
        NodoArbol<Element>* hijo = arbol->getHijoIzq();
        while( hijo != NULL ){
            postorden(lista, hijo);
            hijo = hijo->getHnoDer();
        }
        
        // Luego procesar la raíz
        lista.insertar(arbol->getInfo(), lista.getLength());
    }
}

template <class Element>
void ArbolN<Element>::inorden(Lista<Element>& lista, NodoArbol<Element> *arbol){
    if( arbol != NULL ){
        // Procesar primer hijo
        NodoArbol<Element>* primerHijo = arbol->getHijoIzq();
        if( primerHijo != NULL ){
            inorden(lista, primerHijo);
        }
        
        // Procesar raíz
        lista.insertar(arbol->getInfo(), lista.getLength());
        
        // Procesar hermanos restantes
        if( primerHijo != NULL ){
            NodoArbol<Element>* hermano = primerHijo->getHnoDer();
            while( hermano != NULL ){
                inorden(lista, hermano);
                hermano = hermano->getHnoDer();
            }
        }
    }
}

template <class Element>
bool ArbolN<Element>::operator==(const ArbolN<Element>& otro) const {
    // Comparar pesos primero
    if (this->peso != otro.peso) {
        return false;
    }
    
    // Si ambos son vacíos, son iguales
    if (this->peso == 0 && otro.peso == 0) {
        return true;
    }
    
    // Si uno es vacío y el otro no, son diferentes
    if (this->peso == 0 || otro.peso == 0) {
        return false;
    }
    
    // Comparar recursivamente la estructura completa
    return compararNodos(this->nodoRaiz, otro.nodoRaiz);
}

template <class Element>
bool ArbolN<Element>::operator!=(const ArbolN<Element>& otro) const {
    return !(*this == otro);
}

template <class Element>
ArbolN<Element>& ArbolN<Element>::operator=(ArbolN<Element> tree){
    swap( this->nodoRaiz , tree.nodoRaiz );
    swap( this->peso , tree.peso );

    return *this;
}

template <class Element>
bool ArbolN<Element>::compararNodos(NodoArbol<Element>* nodo1, NodoArbol<Element>* nodo2) const {
    if (nodo1 == NULL && nodo2 == NULL) return true;
    if (nodo1 == NULL || nodo2 == NULL) return false;
    if (nodo1->getInfo() != nodo2->getInfo()) return false;
    
    if (!compararNodos(nodo1->getHijoIzq(), nodo2->getHijoIzq())) return false;
    if (!compararNodos(nodo1->getHnoDer(), nodo2->getHnoDer())) return false;
    
    return true;
}

template <class Element>
void ArbolN<Element>::imprimir() const {
    if (this->nodoRaiz == NULL) {
        cout << "Árbol vacío" << endl;
        return;
    }
    
    // Imprimir la raíz
    cout << this->nodoRaiz->getInfo() << endl;
    
    // Imprimir TODOS los hijos de la raíz
    NodoArbol<Element>* hijoActual = this->nodoRaiz->getHijoIzq();
    
    while (hijoActual != NULL) {
        NodoArbol<Element>* siguienteHijo = hijoActual->getHnoDer();
        bool esUltimoHijo = (siguienteHijo == NULL);
        imprimirNodo(hijoActual, "", esUltimoHijo);
        hijoActual = siguienteHijo;
    }
}

template <class Element>
void ArbolN<Element>::imprimirNodo(NodoArbol<Element>* nodo, string prefijo, bool esUltimo) const {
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
    
    // Preparar el prefijo para el siguiente nivel
    string nuevoPrefijo = prefijo + (esUltimo ? "    " : "│   ");
    
    // Imprimir todos los hijos recursivamente
    NodoArbol<Element>* hijo = nodo->getHijoIzq();
    while (hijo != NULL) {
        NodoArbol<Element>* siguienteHijo = hijo->getHnoDer();
        bool esUltimoHijo = (siguienteHijo == NULL);
        imprimirNodo(hijo, nuevoPrefijo, esUltimoHijo);
        hijo = siguienteHijo;
    }
}

#endif