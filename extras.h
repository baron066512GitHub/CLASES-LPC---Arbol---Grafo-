#include "lista.h"
#include "pila.h"
#include "cola.h"


Lista< Lista<int> > compacta(Lista<int> list){
    Lista< Lista<int> > compact;
    Lista<int> sub;
    int cont = 0, num = 0;
    
    if(list.getLength() > 1){
        while(!list.esVacia()){
            num = list.consultar(0);
            cont++;
            list.eliminar(0);
            if(list.esVacia()){
                sub.insertar(num,0);
                sub.insertar(cont,1);
                compact.insertar(sub, compact.getLength());
            }else{
                if(num != list.consultar(0)){
                    sub.insertar(num,0);
                    sub.insertar(cont,1);
                    compact.insertar(sub, compact.getLength());
                    sub.vaciar();
                    cont = 0;
                }
            }
        }
    }else{
        if(list.getLength() == 1){
            sub.insertar(list.consultar(0), 0);
            sub.insertar(1,1);
            compact.insertar(sub, compact.getLength());
        }
    }
    
    return compact;
}

Lista<int> leerNumeros(){
    int n;

    cin >> n; // Lee la cantidad de números

    Lista<int> listaNumeros;
    for (int i = 0; i < n; i++) {
        int valor;
        cin >> valor;
        listaNumeros.insertarUltimo(valor);
    }
    return listaNumeros;
}

Lista<Lista<string> > invertirListas(Lista<Lista<string> >& vertical) {
    Lista<Lista<string> > horizontal;
    
    if (vertical.esVacia()) {
        return horizontal;
    }

    // Encontrar la máxima longitud entre las sublistas (columnas)
    int max_filas = 0;
    Nodo<Lista<string> >* nodo_columna = vertical.getHead();
    while (nodo_columna != NULL) {
        Lista<string> columna = nodo_columna->getInfo();
        if (columna.longitud() > max_filas) {
            max_filas = columna.longitud();
        }
        nodo_columna = nodo_columna->getNext();
    }

    // Crear las nuevas filas
    for (int fila = 0; fila < max_filas; fila++) {
        Lista<string> nueva_fila;
        
        // Recorrer cada columna y tomar el elemento correspondiente a 'fila'
        Nodo<Lista<string> >* nodo_col = vertical.getHead();
        while (nodo_col != NULL) {
            Lista<string> columna = nodo_col->getInfo();
            
            // Obtener el elemento en la posición 'fila' de la columna actual
            Nodo<string>* nodo_elem = columna.getHead();
            int contador = 0;
            while (nodo_elem != NULL && contador < fila) {
                nodo_elem = nodo_elem->getNext();
                contador++;
            }

            if (nodo_elem != NULL) {
                nueva_fila.insertarUltimo(nodo_elem->getInfo());
            }
            // Si no hay elemento en esta fila, simplemente no lo agregamos

            nodo_col = nodo_col->getNext();
        }

        if (!nueva_fila.esVacia()) {
            horizontal.insertarUltimo(nueva_fila);
        }
    }
    
    return horizontal;
}


Lista< Lista<string> > leerListasVertical() {
    string linea;

    getline(cin, linea); // Consumir el salto de línea después de los números

    Lista< Lista<string> > contenedor;

    while (getline(cin, linea)) {
        Lista<string> listaNombres;
        istringstream iss(linea);
        string palabra;
        while (iss >> palabra) {
            listaNombres.insertarUltimo(palabra);
        }
        contenedor.insertarUltimo(listaNombres);
    }
    contenedor = invertirListas(contenedor);

    return contenedor;
}

void mostrarColumnas(Lista< Lista<string> >& contenedor) {
    int maxCols = 0;
    for (int i = 0; i < contenedor.getLength(); i++) {
        Lista<string> fila = contenedor.consultar(i);
        if (fila.getLength() > maxCols)
            maxCols = fila.getLength();
    }

    for (int col = 0; col < maxCols; col++) {
        Lista<string> columna;
        for (int row = 0; row < contenedor.getLength(); row++) {
            Lista<string> fila = contenedor.consultar(row);
            if (fila.getLength() > col) {
                columna.insertarUltimo(fila.consultar(col));
            }
        }
        cout << "Valores de la columna " << col + 1 << ": ";
        columna.mostrar();
    }
}

Lista<string> obtenerColumna(Lista< Lista<string> >& contenedor, int columna) {
    Lista<string> resultado;
    if (columna < 0) return resultado;

    for (int i = 0; i < contenedor.getLength(); i++) {
        Lista<string> fila = contenedor.consultar(i);
        if (fila.getLength() > columna) {
            resultado.insertarUltimo(fila.consultar(columna));
        }
    }
    return resultado;
}