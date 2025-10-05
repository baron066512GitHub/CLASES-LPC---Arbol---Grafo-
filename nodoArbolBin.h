#ifndef NODOARBOLBIN_H
#define NODOARBOLBIN_H

template <class Element>
class NodoAB{
    private:
        Element info;
        NodoAB<Element> *hijoIzq, *hijoDer;
    public:
        NodoAB();
        NodoAB(Element info, NodoAB<Element> *hijoIzq, NodoAB<Element> *hijoDer);
        // Getters
        Element getInfo();
        NodoAB<Element>* getHijoIzq();
        NodoAB<Element>* getHijoDer();
    
        // Setters
        void setInfo(Element info);
        void setHijoIzq(NodoAB<Element>* hijoIzq);
        void setHijoDer(NodoAB<Element>* hijoDer);
};

template <class Element>
NodoAB<Element>::NodoAB(){
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
    this->info = Element();
}

template <class Element>
NodoAB<Element>::NodoAB(Element info, NodoAB<Element> *hijoIzq, NodoAB<Element> *hijoDer){
    this->hijoIzq = hijoIzq;
    this->hijoDer = hijoDer;
    this->info = info;

}
template <class Element>
Element NodoAB<Element>::getInfo(){
    return this->info;
}

template <class Element>
NodoAB<Element>* NodoAB<Element>::getHijoIzq(){
    return this->hijoIzq;
}

template <class Element>
NodoAB<Element>* NodoAB<Element>::getHijoDer(){
    return this->hijoDer;
}

template <class Element>
void NodoAB<Element>::setInfo(Element info){
    this->info = info;
}

template <class Element>
void NodoAB<Element>::setHijoIzq(NodoAB<Element>* hijoIzq){
    this->hijoIzq = hijoIzq;
}

template <class Element>
void NodoAB<Element>::setHijoDer(NodoAB<Element>* hijoDer){
    this->hijoDer = hijoDer;
}

#endif