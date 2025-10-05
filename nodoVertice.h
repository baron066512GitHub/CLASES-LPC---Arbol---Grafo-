#ifndef NODOVERTICE_H
#define NODOVERTICE_H

template <class Element> class NodoArco;

template <class Element>
class NodoVertice{
    private:
        Element info;
        NodoVertice<Element> *next;
        NodoArco<Element> *listaAdy;
    public:
        NodoVertice();
        NodoVertice(Element info, NodoVertice<Element> *next, NodoArco<Element> *listaAdy);
        // Getters
        Element getInfo();
        NodoVertice<Element>* getNext();
        NodoArco<Element>* getListaAdy();
    
        // Setters
        void setInfo(Element info);
        void setNext(NodoVertice<Element> *next);
        void setListaAdy(NodoArco<Element> *listaAdy);
};

template <class Element>
NodoVertice<Element>::NodoVertice(){
    this->info = Element();
    this->next = NULL;
    this->listaAdy = NULL;
}

template <class Element>
NodoVertice<Element>::NodoVertice(Element info, NodoVertice<Element> *next, NodoArco<Element> *listaAdy){
    this->info = info;
    this->next = next;
    this->listaAdy = listaAdy;
}

template <class Element>
Element NodoVertice<Element>::getInfo(){
    return this->info;
}

template <class Element>
NodoVertice<Element>* NodoVertice<Element>::getNext(){
    return this->next;
}

template <class Element>
NodoArco<Element>* NodoVertice<Element>::getListaAdy(){
    return this->listaAdy;
}

template <class Element>
void NodoVertice<Element>::setInfo(Element info){
    this->info = info;
}

template <class Element>
void NodoVertice<Element>::setNext(NodoVertice<Element> *next){
    this->next = next;
}

template <class Element>
void NodoVertice<Element>::setListaAdy(NodoArco<Element> *listaAdy){
    this->listaAdy = listaAdy;
}

#endif