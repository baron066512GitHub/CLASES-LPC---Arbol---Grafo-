#ifndef NODOARBOL_H
#define NODOARBOL_H

template <class Element>
class NodoArbol{
    private:
        Element info;
        NodoArbol<Element> *hijoIzq, *hnoDer;
    public:
        NodoArbol();
        NodoArbol(Element info, NodoArbol<Element> *hijoIzq, NodoArbol<Element> *hnoDer);
        // Getters
        Element getInfo();
        NodoArbol<Element>* getHijoIzq();
        NodoArbol<Element>* getHnoDer();
    
        // Setters
        void setInfo(Element info);
        void setHijoIzq(NodoArbol<Element> *hijoIzq);
        void setHnoDer(NodoArbol<Element> *hnoDer);
};

template <class Element>
NodoArbol<Element>::NodoArbol(){
    this->hijoIzq = NULL;
    this->hnoDer = NULL;
    this->info = Element();
}

template <class Element>
NodoArbol<Element>::NodoArbol(Element info, NodoArbol<Element> *hijoIzq, NodoArbol<Element> *hnoDer){
    this->hijoIzq = hijoIzq;
    this->hnoDer = hnoDer;
    this->info = info;

}

template <class Element>
Element NodoArbol<Element>::getInfo(){
    return this->info;
}

template <class Element>
NodoArbol<Element>* NodoArbol<Element>::getHijoIzq(){
    return this->hijoIzq;
}

template <class Element>
NodoArbol<Element>* NodoArbol<Element>::getHnoDer(){
    return this->hnoDer;
}

template <class Element>
void NodoArbol<Element>::setInfo(Element info){
    this->info = info;
}

template <class Element>
void NodoArbol<Element>::setHijoIzq(NodoArbol<Element>* hijoIzq){
    this->hijoIzq = hijoIzq;
}

template <class Element>
void NodoArbol<Element>::setHnoDer(NodoArbol<Element>* hnoDer){
    this->hnoDer = hnoDer;
}

#endif