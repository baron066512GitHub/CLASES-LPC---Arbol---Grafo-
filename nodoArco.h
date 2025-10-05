#ifndef NODOARCO_H
#define NODOARCO_H

template <class Element> class NodoVertice;

template <class Element>
class NodoArco{
    private:
        float peso;
        NodoVertice<Element> *info;
        NodoArco<Element> *next;
    public:
        NodoArco();
        NodoArco(float peso, NodoVertice<Element> *info, NodoArco<Element> *next);
        // Getters
        float getPeso();
        NodoVertice<Element>* getInfo();
        NodoArco<Element>* getNext();
    
        // Setters
        void setPeso(float peso);
        void setInfo(NodoVertice<Element> *info);
        void setNext(NodoArco<Element> *next);
};

template <class Element>
NodoArco<Element>::NodoArco(){
    this->peso = 0;
    this->info = NULL;
    this->next = NULL;
}

template <class Element>
NodoArco<Element>::NodoArco(float peso, NodoVertice<Element> *info, NodoArco<Element> *next){
    this->peso = peso;
    this->info = info;
    this->next = next;
}

template <class Element>
float NodoArco<Element>::getPeso(){
    return this->peso;
}

template <class Element>
NodoVertice<Element>* NodoArco<Element>::getInfo(){
    return this->info;
}

template <class Element>
NodoArco<Element>* NodoArco<Element>::getNext(){
    return this->next;
}

template <class Element>
void NodoArco<Element>::setPeso(float peso){
    this->peso = peso;
}

template <class Element>
void NodoArco<Element>::setInfo(NodoVertice<Element> *info){
    this->info = info;
}

template <class Element>
void NodoArco<Element>::setNext(NodoArco<Element> *next){
    this->next = next;
}

#endif