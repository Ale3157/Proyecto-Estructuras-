//-----------------------------------------------------------------------------------------------------------
//---------------------------------------------    LIBRERIAS  --------------------------------------------------
//-----------------------------------------------------------------------------------------------------------

#include <iostream>
#include <string>
#include <windows.h> //para la vsializacion en el terminal
#include <stdlib.h> //para hacer pausas
#include <random> //para dados
#include <ctime>
#include <cstdlib> //para rand
#include <fstream> //para archivos
using namespace std;


//-----------------------------------------------------------------------------------------------------------
//-------------------------------------   ESTRUCTURAS DE DATOS  ---------------------------------------------
//-----------------------------------------------------------------------------------------------------------
struct NodoEquipamiento {
    int id;
    string nombre;
    int dano_absorcion; 
    int costo;
    int tipo;           // 1 para Escudos, 2 para Arma (Blasts)
    
    NodoEquipamiento* siguiente = NULL;
};

struct PilaDefensa {
    NodoEquipamiento* tope = NULL;
};

struct ColaArsenal {
    NodoEquipamiento* frente = NULL;
    NodoEquipamiento* final = NULL;
};

struct Operativo {
    int ID_Clave;    
    string nombre;       
    int clase; //1 Tanque, 2 Asesino, 3 Hacker           
    int bando;  // 1  Neon y 2 para Omega
    int hp_base; 
    PilaDefensa* escudos;
    ColaArsenal* municiones;
};

struct NodoB4 {
    Operativo* ocupantes[3]; 
    NodoB4* hijos[4];         
    int cuenta;              
    bool esHoja;  // Indica si el nodo tiene descendientes

    NodoB4(bool hoja) {
        esHoja = hoja;
        cuenta = 0;
        for (int i = 0; i < 3; i++) ocupantes[i] = NULL;
        for (int i = 0; i < 4; i++) hijos[i] = NULL;
    }
};

//-----------------------------------------------------------------------------------------------------------
//----------------------------------     VARIABLES GLOBALES      --------------------------------------------
//-----------------------------------------------------------------------------------------------------------

const int FILAS = 50;
const int COLSMATRIZ = 150; //seran utilizadas para la impresión del arbol
char lienzo[FILAS][COLSMATRIZ];
int colores[FILAS][COLSMATRIZ];

//-----------------------------------------------------------------------------------------------------------
//----------------------------------     FUNCIONES Y PROCEDIMIENTOS      ------------------------------------
//-----------------------------------------------------------------------------------------------------------

//----------------------------------         AUXILIARES    --------------------------------------------------
//VERIFICAR SI UNA ENTRADA ES NUMERICA
bool esEntero(string entrada) {
   char digitos[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    
   for (int i = 0; i < entrada.length(); i++) {
        bool es_digito=false;
        for (int j = 0; j < 10; j++) {
            if (entrada[i] == digitos[j]) {
                es_digito=true;
                break; //si ya coincidió con un digito, no se recorre los demás
            }
        }

        if (es_digito==false) {
            cin.clear();
            cin.ignore(1000, '\n'); //limpiamos el buffer
            return false; //si no coincidió con ningun digito, es que es un caracter alfanumerico
        }
    }
    return true;
}



//TRANSFORMAR STRING A ENTERO
int transformarAEntero(string entrada) {
    char digitos[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int entero = 0;

    for (int i = 0; i < entrada.length(); i++) {
        int digito;

        for (int j = 0; j < 10; j++) {
            if (entrada[i] == digitos[j]) {
                digito=j;
                entero = (entero * 10) + digito;
                break; //si ya coincidó con un dígito, no recorre los demás
                
            }
        }

    }

    return entero;
}



//AGREGARLE PUNTOS SUSPENSIVOS A UNA PALABRA
void puntosSuspensivos(string entrada) {
    cout<<entrada;
    for (int i=0; i<3; i++) {
        cout<<". ";
        Sleep(1500);
    }
}


//DARLE COLOR A LA TERMINAL
void cambiarColor(int color) {
     SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


//----------------------------------         EQUIPAMIENTO   --------------------------------------------------
//AGREGAR EQUUIPAMIENTO A UNA LISTA ENLAZADA
void agregarEquipamiento(NodoEquipamiento*& cabeza, int id, string nombre, int dano_absorcion, int costo, int tipo) {
    NodoEquipamiento* nuevo = new NodoEquipamiento;
    nuevo->id = id;
    nuevo->nombre = nombre;
    nuevo->dano_absorcion = dano_absorcion;
    nuevo->costo = costo;
    nuevo->tipo = tipo;
    nuevo->siguiente = NULL;

    if (cabeza == NULL) {
        cabeza = nuevo;
    } else {
        NodoEquipamiento* aux = cabeza;
        while (aux->siguiente != NULL) {
            aux = aux->siguiente;
        }
        aux->siguiente = nuevo;
    }
}


//CARGAR EL EQUIPAMIENTO DE BASE
NodoEquipamiento* cargarEquipamientoBase() {
    NodoEquipamiento* catalogo = NULL;
    agregarEquipamiento(catalogo, 1, "Escudo Fisico", 15, 0, 1);
    agregarEquipamiento(catalogo, 2, "Escudo Anti-plasma", 30, 0, 1);
    agregarEquipamiento(catalogo, 3, "Escudo Espejo", 0, 0, 1); 
    agregarEquipamiento(catalogo, 4, "Laser", 25, 0, 2);
    agregarEquipamiento(catalogo, 5, "EMP", 50, 10, 2);
    agregarEquipamiento(catalogo, 6, "Troyano", 0, 0, 2);
    agregarEquipamiento(catalogo, 7, "Disrupcion", 0, 20, 2);
    agregarEquipamiento(catalogo, 8, "Racimo", 20, 0, 2);

    return catalogo;
}

//crear equipamiento
//actualizar equipamiento
//mostrar equipamiento
//borrar equipamiento

//----------------------------------         OPERATIVOS   --------------------------------------------------
//EQUIPAR OPERATIVO
void equiparOperativo(Operativo* op, NodoEquipamiento* listaEquipamiento, int id_equipamiento) {
    PilaDefensa* escudos = op->escudos;
    ColaArsenal* municiones = op->municiones;

    NodoEquipamiento* modelo = listaEquipamiento; 
    while (modelo != NULL && modelo->id != id_equipamiento) {
        modelo = modelo->siguiente;
    }


    // Crea una copia del nodo encontrado
    NodoEquipamiento* nuevo = new NodoEquipamiento();
    nuevo->id = modelo->id;
    nuevo->nombre = modelo->nombre;
    nuevo->dano_absorcion = modelo->dano_absorcion;
    nuevo->costo = modelo->costo;
    nuevo->tipo = modelo->tipo;
    nuevo->siguiente = NULL; 

    if (nuevo->tipo == 1) { 
        nuevo->siguiente = escudos->tope;
        escudos->tope = nuevo;
    } 
    else if (nuevo->tipo == 2) { 
        if (municiones->frente == NULL) {
            // Si la cola está vacía, el nuevo es tanto el frente como el final
            municiones->frente = nuevo;
            municiones->final = nuevo;
        } else {
            // Si ya hay armas, lo enganchamos al final de la fila
            municiones->final->siguiente = nuevo;
            municiones->final = nuevo;
        }
    }
}

//MOSTRAR EQUIPAMIENTO DE UN OPERATIVO
void mostrarEquipamiento(Operativo* op) {
    cambiarColor(13);
    cout << "(ESCUDOS) "<<endl;
    cambiarColor(15);
    if (op->escudos == NULL || op->escudos->tope == NULL) {
        cambiarColor(13);
        cout << "["; cambiarColor(15); cout<<"Sin escudos"; cambiarColor(13); cout<<"]";
    } else {
        NodoEquipamiento* auxE = op->escudos->tope;
        while (auxE != NULL) {
            cambiarColor(13);
            if (auxE->siguiente!=NULL) {
                cout << "["; cambiarColor(15); cout<<auxE->nombre << " | Absorcion: " << auxE->dano_absorcion; cambiarColor(13); cout<<"] <- "; cambiarColor(15);
            }
            else {
                cout << "["; cambiarColor(15); cout<<auxE->nombre << " | Absorcion: " << auxE->dano_absorcion; cambiarColor(13); cout<<"]"; cambiarColor(15);
            }
            auxE = auxE->siguiente;
        }
    }
    cout << endl;
    cout<<endl; 

    cambiarColor(13);
    cout << "(MUNICIONES) "<<endl;
    cambiarColor(15);
    if (op->municiones == NULL || op->municiones->frente == NULL) {
        cambiarColor(13);
        cout << "["; cambiarColor(15); cout<<"Sin municiones"; cambiarColor(13); cout<<"]";
    } else {
        NodoEquipamiento* auxA = op->municiones->frente;
        while (auxA != NULL) {

            cambiarColor(13);
            if (auxA->siguiente!=NULL) {
                cout << "["; cambiarColor(15); cout<<auxA->nombre << " | Dano: " << auxA->dano_absorcion; cambiarColor(13); cout<<"] -> "; cambiarColor(15);
            }
            else {
                cout << "["; cambiarColor(15); cout<<auxA->nombre << " | Dano: " << auxA->dano_absorcion; cambiarColor(13); cout<<"]"; cambiarColor(15);
            }
            auxA = auxA->siguiente;
        }
    }
    cout<<endl;
}


//MOSTRAR EQUIPAMIENTO EN VERSION MINI
void mostrarEquipResumen(Operativo* op, int tipo) {
    if (tipo==1) {
        cout << "ESCUDOS de "<< op->nombre << " (ID: "<<op->ID_Clave<<")"<<endl;
        cambiarColor(15);
        if (op->escudos == NULL || op->escudos->tope == NULL) {
            cout << "[ Sin escudos ]";
        } else {
            NodoEquipamiento* auxE = op->escudos->tope;
            while (auxE != NULL) {
                if (auxE->siguiente!=NULL) {
                    cout << "["<<auxE->nombre <<": "<<auxE->dano_absorcion<<"] <- ";
                }
                else {
                  cout << "["<<auxE->nombre<<": "<<auxE->dano_absorcion<<"] ";
                }
                auxE = auxE->siguiente;
            }
        }
        cout << endl;
    }
    else {
        cambiarColor(15);
        cout << "MUNICIONES de "<<op->nombre<<" (ID: "<<op->ID_Clave<<")"<<endl;
        if (op->municiones == NULL || op->municiones->frente == NULL) {
            cout << "[ Sin municiones ]";
        } else {
            NodoEquipamiento* auxA = op->municiones->frente;
            while (auxA != NULL) {
                if (auxA->siguiente!=NULL) {
                    cout << "["<<auxA->nombre<<": "<<auxA->dano_absorcion<<"] -> "; 
                }
                else {
                   cout << "["<<auxA->nombre <<": "<<auxA->dano_absorcion<<"]"; 
                }
                auxA = auxA->siguiente;
            }
        }

    }
    cout<<endl; 
    cout<<endl;
}


void randomizarEquipamiento(Operativo* op, NodoEquipamiento* listaEquipamiento) {
    if (listaEquipamiento == NULL || op == NULL) return;

    // Contar cuántos escudos (tipo 1) y armas (tipo 2) hay en el catálogo disponibles para ESTE operativo
    int contEscudos = 0;
    int contArmas = 0;
    NodoEquipamiento* aux = listaEquipamiento;
    
    while (aux != NULL) {
        if (aux->tipo == 1) {
            contEscudos++;
        } 
        else if (aux->tipo == 2) {
            // Si NO es hacker (clase 3) y el arma es el Troyano (ID 6), se ignora. 
            // Para cualquier otro caso, se suma al contador de armas disponibles.
            if (!(op->clase != 3 && aux->id == 6)) {
                contArmas++;
            }
        }
        aux = aux->siguiente;
    }
    
    int cantArmas = (rand() % 4) + 1;  // randomizar de 1 a 4 blasts
    int cantEscudos = rand() % 3;      // randomizar de 0 a 2 escudos

    // Randomizar y equipar armas
    if (contArmas > 0) {
        for (int i = 0; i < cantArmas; i++) {
            int indiceRandom = rand() % contArmas;
            int indiceActual = 0;
            
            aux = listaEquipamiento; 
            
            while (aux != NULL) {
                if (aux->tipo == 2) {
                    // Aplicar el mismo filtro: el Troyano es invisible si no es Hacker
                    if (!(op->clase != 3 && aux->id == 6)) {
                        if (indiceActual == indiceRandom) {
                            // Se llama a tu nueva versión de equiparOperativo
                            equiparOperativo(op, listaEquipamiento, aux->id);
                            break;
                        }
                        indiceActual++;
                    }
                }
                aux = aux->siguiente;
            }
        }
    }

    // Randomizar y equipar escudos
    if (contEscudos > 0) {
        for (int i = 0; i < cantEscudos; i++) {
            int indiceRandom = rand() % contEscudos;
            int indiceActual = 0;
            
            aux = listaEquipamiento; 
            
            while (aux != NULL) {
                if (aux->tipo == 1) {
                    if (indiceActual == indiceRandom) {
                        // Se llama a tu nueva versión de equiparOperativo
                        equiparOperativo(op, listaEquipamiento, aux->id);
                        break;
                    }
                    indiceActual++;
                }
                aux = aux->siguiente;
            }
        }
    }

    cambiarColor(10);
    cout<<endl;
    cout << "-- Se equipo al operativo con " << cantArmas << " blasts y " << cantEscudos << " escudos aleatorios." << endl;
    cambiarColor(15);
    cout << endl;
    mostrarEquipamiento(op);
}

//EXISTE UN OPERATIVO CON ESE ID
bool existeOperativo(NodoB4* raiz, int id) {
    bool existe = false;
    NodoB4* actual = raiz;

    while (actual != NULL && existe==false) { //mientras todavia no se haya terminado el arbol y no hayamos encontrado el id
        int i = 0;

        // Buscamos horizontalmente en el nodo actual
        while (i < actual->cuenta && id > actual->ocupantes[i]->ID_Clave) {
            i++;
        }

        
        if (i < actual->cuenta && actual->ocupantes[i]->ID_Clave == id) {
            existe = true;
        } 
        else {
            
            if (actual->esHoja) {
                actual = NULL; // Esto romperá el bucle principal
            } else {
                // Si no es hoja, nos movemos al hijo correspondiente
                actual = actual->hijos[i];
            }
        }
    }

    return existe;
}



// INVOCAR HEROES (AVATARES HISTÓRICOS)
Operativo* invocarHeroe(int id, NodoEquipamiento* listaEquipamiento) {
    Operativo* heroe = new Operativo();
    heroe->ID_Clave = id;
    heroe->escudos = new PilaDefensa();
    heroe->municiones = new ColaArsenal();

    if (id == 10) { // Borin 
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico: Borin 'Corazon de Bronce'!" << endl;
        cambiarColor(15);
        heroe->nombre="Borin 'Corazon de Bronce'";
        heroe->bando = 1;  //neon
        heroe->clase = 1;  //tanque
        heroe->hp_base = 150;

        //Los tanques nacen con 3 escudos fisicos
        for(int i = 0; i < 3; i++) { //tres escudos fisicos
            equiparOperativo(heroe, listaEquipamiento,1);
        }

        // Aparte, Borin tiene 2 blasts de racimo
        for(int i = 0; i < 2; i++) { 
            equiparOperativo(heroe, listaEquipamiento,8);
        }
    } 

    else if (id == 20) { // Dra. Emily Carter
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico: Dra. Emily Carter!" << endl;
        cambiarColor(15);

        heroe->nombre="Dra. Emily Carter";
        heroe->bando = 1;  //neon
        heroe->clase = 3;  // Hacker 
        heroe->hp_base = 60;
        
        // los hackers nacen sin escudos

        for(int i = 0; i < 3; i++) { //La Dra. Emily tiene 3 blasts de tipo troyano
            equiparOperativo(heroe, listaEquipamiento,6);
        }

    } 

    else if (id == 990) { //El asediador
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico:  Gnashrak 'El Asediador'!" << endl;
        cambiarColor(15);
        heroe->nombre="Gnashrak 'El Asediador'";
        heroe->bando = 2;  // Omega
        heroe->clase = 2;  // Asesino 
        heroe->hp_base = 100;
        
        equiparOperativo(heroe, listaEquipamiento,2); //los asesinos nacen con 1 escudo antiplasma

        for(int i = 0; i < 2; i++) { //tiene 2 blasts emp
            equiparOperativo(heroe, listaEquipamiento,5);
        }
       
        equiparOperativo(heroe, listaEquipamiento,7); //tiene 1 blast disrupcion
    } 

    else if (id == 880) { // El Alfa / Paciente Cero
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico: El Alfa / Paciente Cero!" << endl;
        cambiarColor(15);
        heroe->nombre="El Alfa / Paciente Cero";
        heroe->bando = 2;  // Omega
        heroe->clase = 1;  // Tanque 
        heroe->hp_base = 150;

        //Los tanques nacen con 3 escudos fisicos
        for(int i = 0; i < 3; i++) { //tres escudos fisicos
            equiparOperativo(heroe, listaEquipamiento,1);
        }

        equiparOperativo(heroe, listaEquipamiento,3); //Aparte, el afla tiene 1 escudo espejo

        //tiene 3 blasts de racimo
        for(int i = 0; i < 3; i++) { 
            equiparOperativo(heroe, listaEquipamiento,8);
        }
    }
    else {
        heroe=NULL;
    }

    return heroe;
}



//CREAR OPERATIVO
Operativo* crearOperativo(NodoB4* &raiz, NodoEquipamiento* listaEquipamiento, int turno) {
    int n;
    if (turno==1) {
        n=9;
    }
    else {
        n=12;
    }
    cambiarColor(n);
    cout << "---- CREA TU OPERATIVO ---- " << endl;
    cout<<endl;

    int id;
    bool repetir=true; //variable para ayudar a repetir las validaciones
    

    //ID
    while (repetir==true) {
        string id1;
        cambiarColor(n);
        cout << "-> Ingrese el id clave del operativo ";
        cambiarColor(8);
        cout<<"(";
        cambiarColor(4);
        cout<<"! ";
        cambiarColor(8);
        cout<<"Debe ser un numero entero y positivo): ";
        cambiarColor(15);
        cin >> id1;
        cin.ignore(); //limpiar cin
        cout<<endl;

        if (esEntero(id1)==false || id1=="0") { //Validar que sea entero y positivo
            cout<<endl;
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"El id clave de tu operativo ser un numero entero positivo. Intenta de nuevo."<<endl;
            cout<<endl;
            cambiarColor(15);
            system("pause");

        }
        else {
            id= transformarAEntero(id1);
            repetir=existeOperativo(raiz,id); //Validar que el operativo no exista

            if (repetir==true) {
                cout<<endl;
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(8);
                cout<<"Ya existe un operativo de ID "<<id<<". Perdiste esta inyeccion."<<endl;
                cout<<endl;
                cambiarColor(15);
                system("pause");
                return NULL;
            }
        }
    }

    
    Operativo* nuevo=invocarHeroe(id,listaEquipamiento); //si hay un heroe invocado, se guardará como nuevo operativo

    if (nuevo!=NULL) { //si sí se invocó un heroe
        if (nuevo->bando!=turno) {
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(8);
            cout<<"No puedes inyectar heroes del bando enemigo. Perdiste esta inyeccion."<<endl;
            cout<<endl;
            cambiarColor(15);
            system("pause");
            return NULL;
        }
    }
    else { //si no hubo ningun heroe invocado, se procede a crear un nuevo heroe manualmente
        //ID
        nuevo = new Operativo();
        nuevo->ID_Clave=id;

        //NOMBRE
        cambiarColor(n);
        cout << "-> Ingrese el nombre del operativo: ";
        cambiarColor(15);
        getline(cin, nuevo->nombre);
        cout<<endl;
        cout<<endl;

    
        //BANDO
        nuevo->bando=turno;
    
    
        //CLASE
        repetir=true;
        while (repetir==true) {
            //inicializamos los equipos del operativo
            nuevo->escudos = new PilaDefensa();
            nuevo->municiones = new ColaArsenal();
    
            string clase;
            cambiarColor(n);
            cout<<endl;
            cout << "-> Selecciona una Clase para tu operativo"<<endl; 
            cout<<"  1. Tanque     2. Asesino      3. Hacker "<<endl;
            cambiarColor(15);
            cin.ignore();
            cin>>clase;
            
            if (clase=="1") { //los tanques nacen con:
                nuevo->clase=1;
                nuevo->hp_base=150; //150 de hp
                
                //se le encola arma base daño 15
                for(int i = 0; i < 3; i++) { //tres escudos fisicos
                    equiparOperativo(nuevo, listaEquipamiento, 1);
                }
    
                repetir=false;
            } else if (clase=="2") {//los asesinos nacen con:
                nuevo->clase=2;
                nuevo->hp_base = 100; //100 de hp
                equiparOperativo(nuevo, listaEquipamiento, 2); //1 escudo antiplasma
                
    
                repetir=false;
            } else if (clase=="3") {//los hackers nacen sin escudos ni municiones
                nuevo->clase=3;
                nuevo->hp_base=60;
                
    
                repetir=false;
            } else {
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"Introduce una clase valida. Intenta de nuevo."<<endl;
                cout<<endl;
            }
        }
    }
    cambiarColor(10);
    cout<<endl;
    cout << "-- Operativo creado con exito." << endl;
    cout<<endl;
    cambiarColor(13); cout << "ID: "; cambiarColor(15); cout<<nuevo->ID_Clave; cambiarColor(13); cout<<" | HP: "; cambiarColor(15); cout<<nuevo->hp_base; cambiarColor(13); cout<<" | Bando: "; cambiarColor(15); cout<< (nuevo->bando == 1 ? "Neon" : "Omega") << endl;
    cout<<endl;
    mostrarEquipamiento(nuevo);
    system("pause");
    cambiarColor(15);

    return nuevo;
}




//----------------------------------         INSERTAR NODOS   --------------------------------------------------
// DIVIDIR NODOS
void splitNodo(NodoB4* padre, int i, NodoB4* lleno) {
    cout<<endl;
    cambiarColor(14);
    cout << "--- Haciendo split en el nodo: [";
    for (int j = 0; j < lleno->cuenta; j++) {
        cout << lleno->ocupantes[j]->ID_Clave << (j < lleno->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");
    cout<<endl;
    cout<<endl;
    //cout << "--- El operativo central del split [" << lleno->ocupantes[1]->ID_Clave << "] subira al nivel superior." << endl;

    // creamos al hermano derecho con la misma identidad que el original
    NodoB4* nuevo_hermano = new NodoB4(lleno->esHoja);
    nuevo_hermano->cuenta = 1;

    // el tercer ocupante pasa al nuevo hermano
    nuevo_hermano->ocupantes[0] = lleno->ocupantes[2];
    lleno->ocupantes[2] = NULL;

    // si no es hoja, movemos los hijos de la derecha
    if (lleno->esHoja == false) {
        nuevo_hermano->hijos[0] = lleno->hijos[2];
        nuevo_hermano->hijos[1] = lleno->hijos[3];
        lleno->hijos[2] = NULL;
        lleno->hijos[3] = NULL;
    }

    // el nodo original se queda solo con el primer ocupante
    lleno->cuenta = 1;
    // desplazamos los hijos del padre para insertar el nuevo hermano
    for (int j = padre->cuenta; j >= i + 1; j--) {
        padre->hijos[j + 1] = padre->hijos[j];
    }
    padre->hijos[i + 1] = nuevo_hermano;

    // subimos el ocupante central (índice 1) al padre como divisor
    for (int j = padre->cuenta - 1; j >= i; j--) {
        padre->ocupantes[j + 1] = padre->ocupantes[j];
    }
    padre->ocupantes[i] = lleno->ocupantes[1];
    lleno->ocupantes[1] = NULL; // El central ahora vive en el padre
    padre->cuenta++;

    //split visual
    cout<<endl;
    cout << "--- Split completado" << endl;
}





//INSERTAR EN UN NODO QUE NO ESTÁ LLENO AUN
void insertarNoLleno(NodoB4* nodo, Operativo* op) {
    int i = nodo->cuenta - 1;

    if (nodo->esHoja) {
        // Desplazamiento para insertar de menor a mayor
        while (i >= 0 && op->ID_Clave < nodo->ocupantes[i]->ID_Clave) {
            nodo->ocupantes[i + 1] = nodo->ocupantes[i];
            i--;
        }
        nodo->ocupantes[i + 1] = op;
        nodo->cuenta++;
    } else {
        // Navegación vertical (se busca el intervalo correcto según el ID)
        while (i >= 0 && op->ID_Clave < nodo->ocupantes[i]->ID_Clave) {
            i--;
        }
        i++;

        // Si el hijo donde vamos a bajar ya tiene 3 ocupantes, lo dividimos primero
        if (nodo->hijos[i]->cuenta == 3) {
            splitNodo(nodo, i, nodo->hijos[i]);
            // Tras el split, el id  puede ser mayor al nuevo divisor que subió
            if (op->ID_Clave > nodo->ocupantes[i]->ID_Clave) {
                i++;
            }
        }
        insertarNoLleno(nodo->hijos[i], op); //recursivo
    }
}



//INSERTAR NODO
void insertarNodoB4(NodoB4* &raiz, Operativo* op) {
    if (raiz == NULL) {
        raiz = new NodoB4(true);
        raiz->ocupantes[0] = op;
        raiz->cuenta = 1;
        return;
    }

    // si la raíz está llena , el árbol crece hacia arriba
    if (raiz->cuenta == 3) {
        NodoB4* nueva_raiz = new NodoB4(false); // La nueva raíz NUNCA es hoja
        nueva_raiz->hijos[0] = raiz;
        
        splitNodo(nueva_raiz, 0, raiz); // Se divide la raíz antigua

        // dcidimos hacia cuál de los dos nuevos hijos bajar
        int i = 0;
        if (nueva_raiz->ocupantes[0]->ID_Clave < op->ID_Clave) {
            i++;
        }
        insertarNoLleno(nueva_raiz->hijos[i], op);
        raiz = nueva_raiz;
    } else {
        insertarNoLleno(raiz, op);
    }
}




//----------------------------------         EXTIRPAR NODOS   --------------------------------------------------
//PEDIR PRESTADO AL HERMANO IZQUIERDO
void prestarDelAnterior(NodoB4* nodo, int idx) {
    NodoB4* hijo = nodo->hijos[idx];
    NodoB4* hermano = nodo->hijos[idx - 1];
    cout<<endl;
    cambiarColor(14); // amarillo
    cout << "--- El nodo [" << hijo->ocupantes[0]->ID_Clave << "] es minimo. Pidiendo prestamo al hermano IZQUIERDO: [";
    NodoB4* izquierdo = nodo->hijos[idx - 1];
    for (int j = 0; j < izquierdo->cuenta; j++) {
        cout << izquierdo->ocupantes[j]->ID_Clave << (j < izquierdo->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");

    // desplazamos todo en el hijo para hacer espacio al nuevo ocupante
    for (int i = hijo->cuenta - 1; i >= 0; i--)
        hijo->ocupantes[i + 1] = hijo->ocupantes[i];

    if (!hijo->esHoja) {
        for (int i = hijo->cuenta; i >= 0; i--)
            hijo->hijos[i + 1] = hijo->hijos[i];
    }

    // el hijo recibe al padre, el padre recibe al último del hermano
    hijo->ocupantes[0] = nodo->ocupantes[idx - 1];
    if (!hijo->esHoja) hijo->hijos[0] = hermano->hijos[hermano->cuenta];

    nodo->ocupantes[idx - 1] = hermano->ocupantes[hermano->cuenta - 1];

    hijo->cuenta++;
    hermano->cuenta--;
}



//PEDIR PRESTADO AL HERMANO DERECHO
void prestarDelSiguiente(NodoB4* nodo, int idx) {
    NodoB4* hijo = nodo->hijos[idx];
    NodoB4* hermano = nodo->hijos[idx + 1];
    cout<<endl;
    cambiarColor(14); // amarillo
    cout << "--- El hijo [" << hijo->ocupantes[0]->ID_Clave << "] es minimo. Pidiendo prestamo al hermano DERECHO: [";
    NodoB4* derecho = nodo->hijos[idx + 1];
    for (int j = 0; j < derecho->cuenta; j++) {
        cout << derecho->ocupantes[j]->ID_Clave << (j < derecho->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");

    // el hijo recibe al padre
    hijo->ocupantes[hijo->cuenta] = nodo->ocupantes[idx];

    if (!hijo->esHoja)
        hijo->hijos[hijo->cuenta + 1] = hermano->hijos[0];

    // el padre recibe al primero del hermano
    nodo->ocupantes[idx] = hermano->ocupantes[0];

    // Desplazamos todo en el hermano hacia la izquierda
    for (int i = 1; i < hermano->cuenta; i++)
        hermano->ocupantes[i - 1] = hermano->ocupantes[i];

    if (!hermano->esHoja) {
        for (int i = 1; i <= hermano->cuenta; i++)
            hermano->hijos[i - 1] = hermano->hijos[i];
    }

    hijo->cuenta++;
    hermano->cuenta--;
}




//FUSIONAR DOS HEMANOS, SI NINGUNO TIENE ELEMENTOS DE SOBRA
void fusionarNodos(NodoB4* nodo, int idx) {
    cambiarColor(12); 
    NodoB4* hijo = nodo->hijos[idx];
    NodoB4* hermano = nodo->hijos[idx + 1];
    cout<<endl;
    cout << "--- ! Estaciones en limite minimo. Fusionando [";
    for (int j = 0; j < hijo->cuenta; j++) {
        cout << hijo->ocupantes[j]->ID_Clave << (j < hijo->cuenta - 1 ? " | " : "");
    }
    cout << "] con [";
    for (int j = 0; j < hermano->cuenta; j++) {
        cout << hermano->ocupantes[j]->ID_Clave << (j < hermano->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");

    // baajamos al padre al nodo hijo
    hijo->ocupantes[hijo->cuenta] = nodo->ocupantes[idx];

    // copiamos los ocupantes del hermano al hijo
    for (int i = 0; i < hermano->cuenta; i++)
        hijo->ocupantes[i + hijo->cuenta + 1] = hermano->ocupantes[i];

    if (!hijo->esHoja) {
        for (int i = 0; i <= hermano->cuenta; i++)
            hijo->hijos[i + hijo->cuenta + 1] = hermano->hijos[i];
    }

    // desplazamos elementos en el padre para llenar el hueco del que bajó
    for (int i = idx + 1; i < nodo->cuenta; i++)
        nodo->ocupantes[i - 1] = nodo->ocupantes[i];

    for (int i = idx + 2; i <= nodo->cuenta; i++)
        nodo->hijos[i - 1] = nodo->hijos[i];

    hijo->cuenta += hermano->cuenta + 1;
    nodo->cuenta--;

    delete hermano;
}



//QUITAR EN ENLACE DEL NODO A BORRAR SIN BORRAR SUS DATOS
void quitarReferenciaEnHoja(NodoB4* nodo, int id) {
    if (!nodo->esHoja) {
        // si no es hoja, seguimos bajando por el camino mas a la izquierda
        quitarReferenciaEnHoja(nodo->hijos[0], id);
    } else {
        // buscamos la posicion del id en la hoja
        int i = 0;
        while (i < nodo->cuenta && nodo->ocupantes[i]->ID_Clave != id) {
            i++;
        }
        // desplazamos los elementos para eliminar el id de la lista
        for (; i < nodo->cuenta - 1; i++) {
            nodo->ocupantes[i] = nodo->ocupantes[i+1];
        }
        // bajamos la cuenta del nodo
        nodo->cuenta--;
    }
}


//ELIMINAR EQUIPAMIENTO

void eliminarEquipamiento(Operativo* op) {

    // borrrar escudos
    if (op->escudos != NULL) {

        NodoEquipamiento* actual = op->escudos->tope;

        while (actual != NULL) {

            NodoEquipamiento* aux = actual;
            actual = actual->siguiente;
            delete aux; // Borra el nodo de equipamiento
        }

        delete op->escudos; // Borra la estructura de la pila
    }

    //borrar municiones
    if (op->municiones != NULL) {

        NodoEquipamiento* actual = op->municiones->frente;

        while (actual != NULL) {
            NodoEquipamiento* aux = actual;
            actual = actual->siguiente;
            delete aux; // Borra el nodo de equipamiento
        }

        delete op->municiones; // Borra la estructura de la cola

    }
    //borrar operativo
    delete op;
}



//ELIMINAR NODOS RECURSIVAMENTE
void eliminarRecursivo(NodoB4* nodo, int id) {
    int idx = 0;
    // buscar posicion
    while (idx < nodo->cuenta && id > nodo->ocupantes[idx]->ID_Clave) {
        idx++;
    }

    // caso 1: id encontrado en este nodo
    if (idx < nodo->cuenta && nodo->ocupantes[idx]->ID_Clave == id) {
        if (nodo->esHoja) {
            // borrar memoria y extraer de hoja
            Operativo* aBorrar = nodo->ocupantes[idx];
            eliminarEquipamiento(aBorrar); 
            delete aBorrar;
            
            for (int i = idx + 1; i < nodo->cuenta; i++) {
                nodo->ocupantes[i - 1] = nodo->ocupantes[i];
            }
            nodo->cuenta--;
        } 
        else {
            // nodo interno: asegurar que el hijo del sucesor sea estable
            NodoB4* hijoDer = nodo->hijos[idx + 1];
            if (hijoDer->cuenta == 1) {
                // balancear hijo derecho antes de buscar sucesor
                // prestamo del izquierdo (idx)
                if (nodo->hijos[idx]->cuenta > 1) {
                    prestarDelAnterior(nodo, idx + 1);
                } 
                // prestamo del derecho (idx + 2) solo si existe
                else if (idx + 1 < nodo->cuenta && nodo->hijos[idx + 2]->cuenta > 1) {
                    prestarDelSiguiente(nodo, idx + 1);
                } 
                // si no hay prestamo, fusionar
                else {
                    if (idx + 1 <= nodo->cuenta) {
                        fusionarNodos(nodo, idx);
                        // tras fusion, el sucesor ahora esta en el nodo fusionado
                    }
                }
            }

            // buscar sucesor tras balanceo
            NodoB4* hijoSucesor = nodo->hijos[idx + 1];
            while (!hijoSucesor->esHoja) hijoSucesor = hijoSucesor->hijos[0];
            
            // reemplazar dato y limpiar memoria del original
            eliminarEquipamiento(nodo->ocupantes[idx]);
            delete nodo->ocupantes[idx];

            Operativo* sucesor = hijoSucesor->ocupantes[0];
            nodo->ocupantes[idx] = sucesor;
            
            // quitar referencia en hoja sin borrar datos
            quitarReferenciaEnHoja(nodo->hijos[idx + 1], sucesor->ID_Clave);
        }
    } 
    // caso 2: id no esta aqui, bajar
    else {
        if (nodo->esHoja) return;

        // seguro de vida para el descenso
        if (nodo->hijos[idx]->cuenta == 1) {
            if (idx > 0 && nodo->hijos[idx - 1]->cuenta > 1) {
                prestarDelAnterior(nodo, idx);
            }
            else if (idx < nodo->cuenta && nodo->hijos[idx + 1]->cuenta > 1) {
                prestarDelSiguiente(nodo, idx);
            }
            else {
                if (idx < nodo->cuenta) {
                    fusionarNodos(nodo, idx);
                } else {
                    fusionarNodos(nodo, idx - 1);
                    idx--; // corregir posicion por desplazamiento
                }
            }
        }
        eliminarRecursivo(nodo->hijos[idx], id);
    }
}



//ELIMINAR NODOS DESDE LA RAIZ
void eliminarNodoB4(NodoB4* &raiz, int id) {

    // llamar a la funcion recursiva principal
    eliminarRecursivo(raiz, id);

    // si la raiz se quedo sin llaves, el arbol reduce su altura
    if (raiz->cuenta == 0) {
        NodoB4* temp = raiz;
        if (raiz->esHoja) {
            // el arbol quedo totalmente vacio
            raiz = NULL;
        } else {
            // el primer hijo sube a ser la nueva raiz
            raiz = raiz->hijos[0];
        }
        delete temp;
    }
}


//DESTRUIR TODO EL ARBOL
void destruirArbol(NodoB4* nodo) {
    if (nodo == NULL) return;
    if (!nodo->esHoja) {
        for (int i = 0; i <= nodo->cuenta; i++) 
            destruirArbol(nodo->hijos[i]);
    }
    for (int i = 0; i < nodo->cuenta; i++) 
        eliminarEquipamiento(nodo->ocupantes[i]);
    delete nodo;
}



//----------------------------------         MOSTRAR NODOS   ---------------------------------------------------
int calcularAlturaVertical(NodoB4* nodo) {
    if (nodo == NULL) return 0;
    if (nodo->esHoja) return 1; // Una hoja solo ocupa su propia línea

    int alturaTotal = 0;
    for (int i = 0; i <= nodo->cuenta; i++) {
        // Sumamos la altura que requiere cada hijo más un espacio de separación
        alturaTotal += calcularAlturaVertical(nodo->hijos[i]);
    }
    // Añadimos espacios entre los hijos (cuenta de hijos)
    return alturaTotal + (nodo->cuenta); 
}



//CONVIERTE EL ARBOL EN UNA MATRIZ PARA FACILITAR SU IMPRESIÓN EN CONSOLA
void mapearArbol(NodoB4* nodo, int x, int y, bool esRaiz) {
    esRaiz=false;
    if (nodo == NULL || y < 0 || y >= FILAS || x >= COLSMATRIZ) return;
    
    string s = "[ "; // Espacio inicial después del corchete
    for (int i = 0; i < nodo->cuenta; i++) {
        s += to_string(nodo->ocupantes[i]->ID_Clave);
        if (i < nodo->cuenta - 1) {
            s += " | "; 
        } else {
            s += " "; 
        }
    }
    s += "]";

    int idx = 0;
    
    
    if ((x + idx) < COLSMATRIZ) {
        lienzo[y][x + idx] = '[';
        colores[y][x + idx] = esRaiz ? 14 : 15;
    }
    idx++;
    
    if ((x + idx) < COLSMATRIZ) {
        lienzo[y][x + idx] = ' ';
        colores[y][x + idx] = esRaiz ? 14 : 15;
    }
    idx++;

    for (int i = 0; i < nodo->cuenta; i++) {
        string idStr = to_string(nodo->ocupantes[i]->ID_Clave);
        int colorBando = (nodo->ocupantes[i]->bando == 1) ? 9 : 12;
        
        
        for (size_t k = 0; k < idStr.length(); k++) {
            if ((x + idx) < COLSMATRIZ) {
                lienzo[y][x + idx] = idStr[k];
                colores[y][x + idx] = colorBando;
            }
            idx++;
        }
        
        
        if (i < nodo->cuenta - 1) {
            // Espacio antes
            if ((x + idx) < COLSMATRIZ) { lienzo[y][x + idx] = ' '; colores[y][x + idx] = esRaiz ? 14 : 15; }
            idx++;
            
            if ((x + idx) < COLSMATRIZ) { lienzo[y][x + idx] = '|'; colores[y][x + idx] = esRaiz ? 14 : 15; }
            idx++;
            
            if ((x + idx) < COLSMATRIZ) { lienzo[y][x + idx] = ' '; colores[y][x + idx] = esRaiz ? 14 : 15; }
            idx++;
        }
    }

    
    if ((x + idx) < COLSMATRIZ) {
        lienzo[y][x + idx] = ' ';
        colores[y][x + idx] = esRaiz ? 14 : 15;
    }
    idx++;

    if ((x + idx) < COLSMATRIZ) {
        lienzo[y][x + idx] = ']';
        colores[y][x + idx] = esRaiz ? 14 : 15;
    }


    if (!nodo->esHoja) {
        int n = nodo->cuenta;
        int alturaTotalHijos = calcularAlturaVertical(nodo);
        int yActual = y - (alturaTotalHijos / 2);

        int yPrimero = -1;
        int yUltimo = -1;

        for (int i = n; i >= 0; i--) {
            int alturaHijo = calcularAlturaVertical(nodo->hijos[i]);
            int yHijo = yActual + (alturaHijo / 2);

            if (i == n) yPrimero = yHijo;
            yUltimo = yHijo;

            // Dibujar la linea horizontal hacia el hijo
            for (int j = x + s.length() + 1; j < x + 12; j++) {
                if (j < COLSMATRIZ) {
                    lienzo[yHijo][j] = '-'; 
                    colores[yHijo][j] = 8;
                }
            }

            // Colocar el conector correspondiente
            if (i == n) lienzo[yHijo][x + s.length()] = 'r'; 
            else if (i == 0) lienzo[yHijo][x + s.length()] = 'L'; 
            else lienzo[yHijo][x + s.length()] = 'T'; 
            
            colores[yHijo][x + s.length()] = 8;

            // Llamada recursiva
            mapearArbol(nodo->hijos[i], x + 12, yHijo, false);
            yActual += alturaHijo + 1;
        }

        for (int i = yPrimero + 1; i < yUltimo; i++) {
            if (lienzo[i][x + s.length()] == ' ') {
                lienzo[i][x + s.length()] = 'v'; 
                colores[i][x + s.length()] = 8;
            }
        }
    }
}



//IMPRIMIR EL ARBOL COMPLETO
void mostrarArbol(NodoB4* raiz) {

    // --- SECCIÓN DE LEYENDA ADICIONADA BAJO EL ÁRBOL ---
    cout << endl;
    cambiarColor(9);  // Azul Claro
    cout << "* Bando Neon ";
    cambiarColor(12); 
    cout << "  * Bando Omega " << endl;
    cambiarColor(8);
    
    cout<<endl;
    cout<<endl;

    cambiarColor(15);
    if (raiz == NULL) {
        cambiarColor(8);
        cout << "      [ El sistema esta vacio ]" << endl;
    } else {
        // Limpiar el lienzo y la matriz de colores antes de empezar
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLSMATRIZ; j++) {
                lienzo[i][j] = ' ';
                colores[i][j] = 7;
            }
        }

        
        mapearArbol(raiz, 2, FILAS / 2, true);

        for (int i = 0; i < FILAS; i++) {
            bool filaVacia = true;
            for (int j = 0; j < COLSMATRIZ; j++) {
                if (lienzo[i][j] != ' ') filaVacia = false;
            }

            if (!filaVacia) {
                for (int j = 0; j < COLSMATRIZ; j++) {
                    cambiarColor(colores[i][j]);
                    
                    if (lienzo[i][j] == 'r') cout << "┌";
                    else if (lienzo[i][j] == 'L') cout << "└";
                    else if (lienzo[i][j] == 'T') cout << "├";
                    else if (lienzo[i][j] == 'v') cout << "│";
                    else if (lienzo[i][j] == '-') cout << "─";
                    else cout << lienzo[i][j];
                }
                cout << endl;
            }
        }

    }

    cout<<endl;
    cout<<endl;
    cambiarColor(15);
}



//-----------------------------------------------------------------------------------------------------------
//-------------------------------------   ARCHIVOS  ---------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------
//CARGAR PERSONAJES A PARTIR DE ARCHIVO
void cargarPersonajes(NodoB4* &raiz, int turno) {
    string ruta_archivo;
    
    cout << endl;
    cambiarColor(13);
    cout << "-> Ingrese el nombre del archivo a cargar";
    cambiarColor(8);
    cout<<" (ej. personajes.txt): ";
    cambiarColor(15);
    cin >> ruta_archivo;
    cin.ignore(); // Limpiar el buffer de entrada

    ifstream archivo(ruta_archivo);
    
    // Validación de apertura del archivo
    if (!archivo.is_open()) {
        cout << endl;
        cambiarColor(4); 
        cout << "! ERROR:";
        cambiarColor(8);
        cout<<" No se pudo abrir el archivo '" << ruta_archivo << "'." << endl;
        cambiarColor(15); 
        system("pause");
        return;
    }

    string linea;
    
    // Ignorar cabecera
    getline(archivo, linea); 
    getline(archivo, linea); 

    // Leer el archivo en bloques de 7 líneas por personaje
    while (getline(archivo, linea)) {
        if (linea.empty()) continue; 

        Operativo* op = new Operativo();
        
        // Linea 1: id
        op->ID_Clave = stoi(linea); 
        
        // Linea 2: nombre
        getline(archivo, op->nombre); 

        // Inicializar sus escudos y municiones
        op->escudos = new PilaDefensa();
        op->municiones = new ColaArsenal();
        op->clase = 1; // Como son operativos precargados, todos son tanques

        // Linea 3: fortaleza
        string fortalezaStr;
        getline(archivo, fortalezaStr); 

        // Linea 4: daño
        string danoStr;
        getline(archivo, danoStr); 

        // Linea 5: salud
        string saludStr;
        getline(archivo, saludStr); 
        op->hp_base = stoi(saludStr); 

        // Linea 6: rapidez
        string rapidezStr;
        getline(archivo, rapidezStr); 

        // Linea 7: separador
        string separadorStr;
        getline(archivo, separadorStr); 

        // Procesamos el bando
        if (fortalezaStr[0] != '-') {
            // Es Aliado (tercera linea tiene un numero)
            op->bando = turno; 
            
            NodoEquipamiento* escudo = new NodoEquipamiento();
            escudo->id = 100; 
            escudo->nombre = "Escudo Base";
            escudo->dano_absorcion = stoi(fortalezaStr);
            escudo->costo = 0;
            escudo->tipo = 1;
            escudo->siguiente = NULL;

            op->escudos->tope = escudo;

        } else {
            // Es Enemigo (cuarta linea tiene un numero)
            op->bando = (turno == 1) ? 2 : 1; 
            
            NodoEquipamiento* arma = new NodoEquipamiento();
            arma->id = 200; 
            arma->nombre = "Arma Base";
            arma->dano_absorcion = stoi(danoStr);
            arma->costo = 0;
            arma->tipo = 2;
            arma->siguiente = NULL;

            op->municiones->frente = arma;
            op->municiones->final = arma;
        }

        // Se agrega al nodo
        insertarNodoB4(raiz, op);

        // Confirmación visual
        string nombreBando = (op->bando == 1) ? "Neon" : "Omega";
        cambiarColor(10); 
        cout << "-- " << op->nombre << " insertado con exito! "; 
        cambiarColor(8);
        cout << " (Bando: " << nombreBando 
             << " | Salud: " << op->hp_base << " | ";
        
        if (op->escudos->tope != NULL) {
            cout << "Sus escudos le dan fortaleza de " << op->escudos->tope->dano_absorcion << ")" << endl;
        } else {
            cout << "Sus armas causan un dano de " << op->municiones->frente->dano_absorcion << ")" << endl;
        }
        cambiarColor(15); 
        cout << endl;
    }

    archivo.close();
    
    cout << endl;
    cambiarColor(10); 
    cout << "-- Archivo cargado con exito." << endl;
    cambiarColor(15);
}



//CARGAR EQUIPAMIENTO DESDE ARCHIVO
void cargarEquipamiento(NodoEquipamiento* &listaEquipamiento, int tipo) {
    string ruta_archivo;
    
    cout << endl;
    cambiarColor(13);
    cout << "-> Ingrese el nombre o ruta del archivo de equipamiento a cargar ";
    cambiarColor(8);
    if (tipo == 1) {
        cout << "(ej: escudos.txt): " << endl;
    }
    else {
        cout << "(ej: armas.txt): " << endl;
    }
    cambiarColor(15);
    cin >> ruta_archivo;
    cin.ignore(); 

    ifstream archivo(ruta_archivo);
    
    
    if (!archivo.is_open()) {
        cout << endl;
        cambiarColor(4); 
        cout << "! ERROR: ";
        cambiarColor(8);
        cout << "No se pudo abrir el archivo '" << ruta_archivo << "'." << endl;
        system("pause");
        return;
    }

    cout << endl;
    cambiarColor(13);
    puntosSuspensivos("Cargando archivo");
    cout << endl;

    // Buscar el ID del último equipamiento en la lista actual
    int ultimoId = 0;
    NodoEquipamiento* aux = listaEquipamiento;
    NodoEquipamiento* ultimoNodo = NULL;
    
    if (aux != NULL) {
        while (aux->siguiente != NULL) {
            aux = aux->siguiente;
        }
        ultimoId = aux->id;
        ultimoNodo = aux; 
    }

    string linea;
    int omitidos = 0; 

    // Ignorar la cabecera 
    getline(archivo, linea); 
    getline(archivo, linea); 

    while (getline(archivo, linea)) {
        if (linea.empty()) continue; 
        
        // Variables temporales para leer los datos antes de crear el nodo
        string nombreTemp;
        string categoriaStr;
        string danoStr;
        string municionStr;
        string costoStr;
        string separadorStr;

        // Linea 2: nombre
        getline(archivo, nombreTemp); 

        // Linea 3: tipo
        getline(archivo, categoriaStr); 

        // Linea 4: daño/absorcion
        getline(archivo, danoStr); 

        // Linea 5: municion
        getline(archivo, municionStr); 

        // Linea 6: costo
        getline(archivo, costoStr); 

        // Linea 7: separador
        getline(archivo, separadorStr); 

        // VALIDACIÓN DE DUPLICADO POR NOMBRE
        bool duplicado = false;
        NodoEquipamiento* verificador = listaEquipamiento;
        while (verificador != NULL) {
            if (verificador->nombre == nombreTemp) {
                duplicado = true;
                break;
            }
            verificador = verificador->siguiente;
        }

        if (duplicado == true) {
            omitidos++; 
            continue;   
        }

        // Si no está duplicado, creamos el nodo de manera segura
        NodoEquipamiento* nuevo = new NodoEquipamiento();
        
    
        ultimoId++;
        nuevo->id = ultimoId;
        nuevo->nombre = nombreTemp;
        nuevo->dano_absorcion = stoi(danoStr); 
        nuevo->costo = stoi(costoStr); 
        nuevo->tipo = tipo;
        nuevo->siguiente = NULL;

        
        if (listaEquipamiento == NULL) {
            listaEquipamiento = nuevo;
            ultimoNodo = nuevo;
        } else {
            ultimoNodo->siguiente = nuevo;
            ultimoNodo = nuevo;
        }
    }

    archivo.close();
    
    cout << endl;
    cambiarColor(10); 
    cout << "-- Archivo cargado con exito." << endl;
    
    if (omitidos > 0) {
        cambiarColor(14); 
        if (tipo == 1) {
            cout << "! Hubo " << omitidos << " escudo(s) que no se añadieron por estar duplicados." << endl;
        } else {
            cout << "! Hubo " << omitidos << " arma(s) que no se añadieron por estar duplicadas." << endl;
        }
    }
    
    cambiarColor(15);
    cout << endl;
    system("pause");
}

//-----------------------------------------------------------------------------------------------------------
//-------------------------------------   JUEGO  ------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------
//INYECTAR OPERATIVO
void inyectarOperativo(NodoB4* &raiz, NodoEquipamiento* listaEquipamiento, int turno, int &inyecciones, int n) {
    Operativo* nuevo_operativo= crearOperativo(raiz, listaEquipamiento, turno);
    cout<<endl;
    if (nuevo_operativo!=NULL) { //si se pudo crear el operativo
        cout<<endl;
        cambiarColor(n);
        puntosSuspensivos("Equipando al operativo aleatoriamente");
        randomizarEquipamiento(nuevo_operativo, listaEquipamiento);
        cout<<endl;
        cambiarColor(n);
        puntosSuspensivos("Inyectando operativo");
        cout<<endl;
        insertarNodoB4(raiz,nuevo_operativo);
    
        cambiarColor(10);
        cout<<"-- Fue inyectado con exito!"<<endl;
        cambiarColor(15);
        inyecciones++; //como la inyeccion fue exitosa, se le suma
        system("pause");

    }
}



//EL OPERATIVO SE DEFIENDE CON SUS ESCUDOS
void defenderOperativo(Operativo* atacante, Operativo* victima, int dano, NodoB4* &raiz, int n) {
    // Si la víctima tiene al menos un escudo en su pila
    int b;
    if (victima->bando==1) {
        b=9;
    }
    else {
        b=12;
    }
    cambiarColor(b);

    cout<<"- SE DEFIENDE EL OPERATIVO ID: "<<victima->ID_Clave<<endl;
    cout<<"+ HP inicial: "<<victima->hp_base<<endl;
    cout<<endl;
    if (victima->escudos->tope != NULL) {
        NodoEquipamiento* escudo = victima->escudos->tope;

        cout<<endl;
        mostrarEquipResumen(victima,1);
        cout<<endl;
        system("pause");

        if (escudo->nombre == "Escudo Espejo") {
            cambiarColor(n);
            cout << "-> ";
            cambiarColor(15);
            cout << " El operativo "<<victima->ID_Clave << " usa Escudo Espejo! ";
            cambiarColor(8);
            cout<<"El dano (" << dano << ") se refleja a " << atacante->ID_Clave << endl;
            cambiarColor(10);
            cout<<endl;
            cout << "+ HP del operativo " << atacante->ID_Clave << atacante->hp_base << endl;
            cout<<endl;
            
            // Dañar al atacante
            atacante->hp_base -= dano;
            if (atacante->hp_base <= 0) {
                cambiarColor(4);
                cout << "X " << atacante->ID_Clave << " se aniquilo a si mismo por el reflejo!" << endl;
                cambiarColor(15);
                eliminarNodoB4(raiz, atacante->ID_Clave);
            }
            
            // El Escudo Espejo se destruye tras su uso 
            victima->escudos->tope = escudo->siguiente;
            delete escudo;

        } else {
            cambiarColor(n);
            cout << "-> ";
            cambiarColor(15);
            cout << "El operativo "<< victima->ID_Clave << " usa " << escudo->nombre;
            cambiarColor(8);
            cout << " (Absorcion: " << escudo->dano_absorcion << ")." << endl;
            cambiarColor(15);
            cout<<endl;
            
            int danoRestante = dano - escudo->dano_absorcion; 
            
            if (danoRestante >= 0) {
                // El escudo se rompe porque el daño igualó o superó la absorción
                cambiarColor(4);
                cout << "X El escudo se rompio! ";
                cambiarColor(8);
                if (danoRestante > 0) {
                    cout << victima->ID_Clave << " recibe " << danoRestante << " de dano directo a su HP." << endl;
                    victima->hp_base -= danoRestante;
                } else {
                    cout << "Absorbio el golpe justo, pero el escudo se destruyo" << endl;
                }
                
                // POP del escudo roto
                victima->escudos->tope = escudo->siguiente;
                delete escudo;

            } else {
                // El daño restante es negativo, lo que significa que el escudo SOBREVIVE
                escudo->dano_absorcion -= dano; // Se reduce la absorción disponible
                cout<<endl;
                cambiarColor(10);
                cout << "-- El escudo absorbio el impacto. HP intacto.";
                cambiarColor(8);
                cout<<" (Nueva absorcion: " << escudo->dano_absorcion << ")." << endl;
                //se queda en el tope de la pila
            }
        }

    } else {
        cambiarColor(n);
        cout << "-> ";
        cambiarColor(15);
        cout << "El operativo "<< victima->ID_Clave << " no tiene escudos! ";
        cambiarColor(8);
        cout<<"Recibe " << dano << " de dano directo." << endl;
        victima->hp_base -= dano;
    }

    // Verificar si la víctima murió tras recibir el daño a su HP
    if (victima->hp_base <= 0) {
        cout<<endl;
        cambiarColor(4);
        cout << "X El operativo " << victima->ID_Clave<< " murio en combate." << endl;
        cambiarColor(15);
        eliminarNodoB4(raiz, victima->ID_Clave);
    } else {
        cambiarColor(10);
        cout << "+ HP restante del operativo " << victima->ID_Clave << ": " << victima->hp_base << endl;
        cambiarColor(15);
    }
}



//EL OPERATIVO DISPARA
void atacarOperativo(Operativo* atacante, Operativo* victima, NodoB4* &raiz, NodoB4* nodoActual, int n) {
    if (atacante->municiones->frente == NULL) {
        cambiarColor(n);
        cout << "-> ";
        cambiarColor(15); cout<<" Al operativo " << atacante->ID_Clave << " no le quedan armas para atacar." << endl;
        cambiarColor(15);
        return;
    }

    //Desencolar la primera arma disponible (Pop de la Cola)
    NodoEquipamiento* arma = atacante->municiones->frente;
    atacante->municiones->frente = arma->siguiente;
    if (atacante->municiones->frente == NULL) {
        atacante->municiones->final = NULL;
    }
    int a;
    int v;

    
    cambiarColor(n);
    cout << "-> ";
    cambiarColor(15);
    cout << "Operativo " << atacante->ID_Clave<< " ataca al operativo " << victima->ID_Clave << " usando " << arma->nombre  << endl;
    cambiarColor(15);
    cout<<endl;

    //Cobrar costo
    if (arma->costo > 0) {
        atacante->hp_base -= arma->costo;
        cambiarColor(n);
        cout << "-> ";
        cambiarColor(15);
        cout << "El operativo "<< atacante->ID_Clave << " sufre " << arma->costo << " de retroceso por usar su arma." << endl;
        cambiarColor(10);
        cout<< " + HP restante del operativo:  "<<atacante->ID_Clave;
        
        if (atacante->hp_base <= 0) {
            cambiarColor(4);
            cout << "X El operativo " << atacante->ID_Clave << " muere por el retroceso de su propia arma!" << endl;
            cambiarColor(15);
            eliminarNodoB4(raiz, atacante->ID_Clave);
            delete arma; // Limpiamos el arma usada
            return;      // El combate termina aquí porque el atacante murió antes de impactar
        }
    }
    
    
    if (arma->nombre == "Troyano") {
        victima->bando = atacante->bando;
        cambiarColor(n);
        cout << "-> ";
        cambiarColor(15);
        cout << ">>> Efecto Troyano: El operativo " << victima->ID_Clave << " ha sido hackeado!";
        cambiarColor(8);
        cout<<" Ignora sus escudos y ahora pertenece al bando " << victima->bando << "." << endl;
        cambiarColor(15);
        cout<<endl;
        
    } 
    
    else if (arma->nombre == "Racimo") {
        cambiarColor(n);
        cout << "-> ";
        cambiarColor(15);
        cout << ">>> Efecto Racimo: Se desata dano a los hijos directos!" << endl;
        cout<<endl;

        // Impacto a la víctima principal
        defenderOperativo(atacante, victima, 20, raiz,n);

        // Daño a los enemigos en los hijos DIRECTOS
        if (nodoActual != NULL && !nodoActual->esHoja) {
            for (int i = 0; i <= nodoActual->cuenta; i++) {
                NodoB4* hijo = nodoActual->hijos[i];
                if (hijo != NULL) {
                    for (int j = 0; j < hijo->cuenta; j++) {
                        Operativo* objetivoAoE = hijo->ocupantes[j];
                        // Verificar que no sea aliado antes de dañar
                        if (objetivoAoE->bando != atacante->bando) {
                            cout<<endl;
                            cambiarColor(n);
                            cout << "-> ";
                            cambiarColor(15);
                            cout << "Onda expansiva alcanza a " << objetivoAoE->ID_Clave;
                            system("pause");
                            defenderOperativo(atacante, objetivoAoE, 20, raiz,n);
                        }
                    }
                }
            }
        }
    } 
    else {
        // Arma común
        system("pause");
        defenderOperativo(atacante, victima, arma->dano_absorcion, raiz,n);
    }

    //Desencolar arma
    delete arma;
}



//FUNCION PARA LANZAR DADO
int lanzarDado(int n) {
    static std::mt19937 gen(std::random_device{}() ^ 
                            (static_cast<unsigned int>(std::time(0)) + 
                             static_cast<unsigned int>(std::clock()))); 
    
    // 1 a 3 inyecciones
    std::uniform_int_distribution<> distr(1, 3);

    int valorDado = distr(gen);

    // Arte ASCII adaptado para las caras del 1 al 3
    std::string caras[4][5] = {
        {"", "", "", "", ""}, 
        {" ----- ", "|       |", "|   o   |", "|       |", " ----- "}, // 1
        {" ----- ", "|   o   |", "|       |", "|   o   |", " ----- "}, // 2
        {" ----- ", "|   o   |", "|   o   |", "|   o   |", " ----- "}  // 3
    };

    cambiarColor(n); 
    puntosSuspensivos("Lanzando el dado");
    cambiarColor(15); 
    
    cout << endl;
    for (int i = 0; i < 5; i++) {
        cout << "  " << caras[valorDado][i] << endl;
    }

    cout<<endl;
    cambiarColor(n); 
    cout << "-> ";
    cambiarColor(15);

    if (n==9) {

        cout<<" Se inyectaran " << valorDado << " operativo(s) neon en este turno." << endl;
    }
    else {
        cout<<" Se inyectaran " << valorDado << " operativo(s) omgega en este turno." << endl;
    }
    cambiarColor(15); 
    cout<<endl;

    return valorDado;
}



//COMBATE (SE DISPARA AL ENEMGO DE MAYOR ID Y ESTE SE DEFIENDE)
void Combate(NodoB4* nodo, NodoB4* &raiz, int nivel, int n) {
    if (nodo == NULL) return;

    bool hayNeon = false;
    bool hayOmega = false;
    
    for (int i = 0; i < nodo->cuenta; i++) {
        if (nodo->ocupantes[i] != NULL) {
            if (nodo->ocupantes[i]->bando == 1) hayNeon = true;
            if (nodo->ocupantes[i]->bando == 2) hayOmega = true;
        }
    }

    cout<<endl;
    cambiarColor(n);
    cout << "-> Escaneando Estacion (Nivel " << nivel;
    puntosSuspensivos(")");
    cambiarColor(15);
    cout<<endl;

    if (hayNeon && hayOmega) {
        cambiarColor(4); 
        cout << "! Conflicto detectado" << endl;
        cambiarColor(15);

        for (int i = 0; i < nodo->cuenta; i++) {
            Operativo* atacante = nodo->ocupantes[i];
            
            if (atacante == NULL || atacante->hp_base <= 0) continue;
            int b; 
            if (atacante->bando==1) {
                b=9;
            }
            else {
                b=12;
            }

            cambiarColor(b);
            cout<<endl;
            cout<<"- ATACA EL OPERATIVO ID: "<<atacante->ID_Clave<<endl;
            cout<<"+ HP INICIAL: "<<atacante->hp_base<<endl;
            cout<<endl;
            mostrarEquipResumen(atacante,2);
            cambiarColor(8);
            system("pause");
            cout<<endl;
            Operativo* victima = NULL;
            cambiarColor(15);
            //buscar el id mas alto del bando enemigo
            for (int j = nodo->cuenta - 1; j >= 0; j--) { 
                Operativo* posible_victima = nodo->ocupantes[j];
                if (posible_victima != NULL && posible_victima->bando != atacante->bando && posible_victima->hp_base > 0) {
                    victima = posible_victima;
                    break;
                }
            }

            if (victima != NULL) {
                atacarOperativo(atacante, victima, raiz, nodo,n);
            }
            cout<<endl;
            cambiarColor(8);
            system("pause");
        }
    } else {
        cambiarColor(n); 
        cout<<endl; 
        cout << "-- Area despejada. No hay operativos de distintos bandos en esta estacion." << endl;
        cout<<endl;
        cambiarColor(15);
        system("pause");
    }

    //Buscar las proximas estaciones
    if (!nodo->esHoja) {
        for (int i = 0; i <= nodo->cuenta; i++) {
            Combate(nodo->hijos[i], raiz, nivel + 1,n);
        }
    }
}




//CONTAR OPERATIVOS VIVOS
void contarFacciones(NodoB4* nodo, int &cantNeon, int &cantOmega) {
    if (nodo == NULL) return;
    
    // Contar los operativos en el nodo actual
    for (int i = 0; i < nodo->cuenta; i++) {
        if (nodo->ocupantes[i]->bando == 1) cantNeon++;
        else if (nodo->ocupantes[i]->bando == 2) cantOmega++;
    }
    
    // Si no es hoja, bajar recursivamente por los hijos (Preorden)
    if (!nodo->esHoja) {
        for (int i = 0; i <= nodo->cuenta; i++) {
            contarFacciones(nodo->hijos[i], cantNeon, cantOmega);
        }
    }
}




//VERIFICAR LAS CONDICIONES DE VICTORIA
bool verificarVictoria(NodoB4* raiz, int totalInyectados, int &turnosDominioNeon, int &turnosDominioOmega) {
    if (raiz == NULL) return false; 

    int cantNeon = 0;
    int cantOmega = 0;
    
    contarFacciones(raiz, cantNeon, cantOmega);

    //Aniquilacion
    if (cantNeon > 0 && cantOmega == 0 && totalInyectados > 0) {
        cout<<endl;
        cambiarColor(9); 
        cout << ">>> Aniquilacion total por la Resistencia Neon!" << endl;
        cambiarColor(15);
        return true;
    } else if (cantOmega > 0 && cantNeon == 0 && totalInyectados > 0) {
        cambiarColor(12); 
        cout<<endl;
        cout << ">>> Aniquilacion total por la Corporacion OMEGA!" << endl;
        cambiarColor(15);
        return true;
    }

    

    //Dominacion en la raiz
    bool raizSoloNeon = true;
    bool raizSoloOmega = true;
    int mayorID_Raiz = -1;
    int bando_MayorID = 0;

    // Evaluamos quién está sentado en la raíz actual
    for (int i = 0; i < raiz->cuenta; i++) {
        if (raiz->ocupantes[i]->bando == 1) raizSoloOmega = false;
        if (raiz->ocupantes[i]->bando == 2) raizSoloNeon = false;

        // Guardamos el mayor ID por si hay un empate a los 60 turnos
        if (raiz->ocupantes[i]->ID_Clave > mayorID_Raiz) {
            mayorID_Raiz = raiz->ocupantes[i]->ID_Clave;
            bando_MayorID = raiz->ocupantes[i]->bando;
        }
    }

    // Aumentar o reiniciar contadores de dominio de raiz
    if (raizSoloNeon && raiz->cuenta > 0) {
        turnosDominioNeon++;
        turnosDominioOmega = 0;
    } else if (raizSoloOmega && raiz->cuenta > 0) {
        turnosDominioOmega++;
        turnosDominioNeon = 0;
    } else {
        // La raíz está compartida o vacía, se rompe la racha
        turnosDominioNeon = 0;
        turnosDominioOmega = 0;
    }

    if (turnosDominioNeon >= 3) {
        cambiarColor(9);
        cout<<endl;
        cout << ">>> La Resistencia Neon ha hackeado Yggdrasil desde la Raiz!" << endl;
        cambiarColor(15);
        return true;
    }
    if (turnosDominioOmega >= 3) {
        cambiarColor(12);
        cout<<endl;
        cout << ">>> La Corporacion OMEGA ha hackeado Yggdrasil desde la Raiz!" << endl;
        cambiarColor(15);
        return true;
    }

   
    //Max 60 inyecciones
    if (totalInyectados >= 60) {
        cambiarColor(14); 
        cout<<endl;
        cout << ">>> Limite de 60 inyecciones alcanzado! Yggdrasil cierra sus puertos." << endl;
        cambiarColor(15);
        cout<<endl;
        cout << ">>> CONTEO FINAL DE TROPAS " << endl;
        cout << "Resistencia Neon: " << cantNeon << " sobrevivientes." << endl;
        cout << "Corporacion Omega: " << cantOmega << " sobrevivientes." << endl;
        cout<<endl;

        if (cantNeon > cantOmega) {
            cambiarColor(9);
            cout << ">>> La Resistencia Neon GANA!" << endl;
            cambiarColor(15);
        } 
        else if (cantOmega > cantNeon) {
            cambiarColor(12);
            cout << ">>> La Corporacion OMEGA GANA!" << endl;
            cambiarColor(15);
        } 
        else { 
            cout<<endl;
            cambiarColor(13);
            cout << ">>> Empate en tropas! Desempatando por mayor ID en la Raiz..." << endl;
            cout<<endl;
            
            if (bando_MayorID == 1) {
                cambiarColor(9);
                cout << ">>> La Resistencia Neon GANA el desempate ";
                cambiarColor(8);
                cout<<"(ID mas alto: " << mayorID_Raiz << ")!" << endl;
            } else if (bando_MayorID == 2) {
                cambiarColor(12);
                cout << ">>> La Corporacion OMEGA GANA el desempate ";
                cambiarColor(8);
                cout<<" (ID mas alto: " << mayorID_Raiz << ")!" << endl;
            } else {
                cout << ">>> Empate absoluto (Raiz vacia). El ciberespacio colapsa." << endl;
            }
            cambiarColor(15);
        }
        system("pause");
        return true;
    }

    return false;
}


//FUNCION QUE IMPRIME PISTOLA
void imprimirDibujo(int turno) {
    if (turno == 1) { 
        cambiarColor(9); 
        cout << "        __,_____" << endl;
        cout << " NEON  / __.==--\"" << endl;
        cout << "      /#(-'" << endl;
        cout << "      `-'" << endl;
    }
    else {
        cambiarColor(12); 
        cout << "        __,_____" << endl;
        cout << " OMEGA / __.==--\"" << endl;
        cout << "      /#(-'" << endl;
        cout << "      `-'" << endl;
    }
}


//TURNO DE JUEGO
void Turno(NodoB4* &raiz, int &turno, int &inyecciones, NodoEquipamiento* listaEquipamiento) { 
    int n;
    if (turno==1) {
        n=9;
    }
    else {
        n=12;
    }
    
    imprimirDibujo(turno);
    cout<<endl;
    cout<<endl;
    cambiarColor(n);
    cout << "--- ESTADO INICIAL ---" << endl;
    cout<<endl;
    mostrarArbol(raiz);
    cout<<endl;
    cambiarColor(n);
    cout << "--- FASE DE INYECCION ---" << endl;
    cout<<endl;

    int cantidadInyecciones = lanzarDado(n);

    for (int i = 0; i < cantidadInyecciones; i++) {
        //No inyectar si ya se llegó al límite de 60
        if (inyecciones >= 60) {
            cout<<endl;
            cambiarColor(4);
            cout << "! ERROR: ";
            cambiarColor(8);
            cout<<"Limite de inyecciones alcanzadas (60/60). No se permiten mas inyecciones." << endl;
            cambiarColor(15);
            break;
        }
        cambiarColor(n);
        cout<<endl;
        cout << ">> Inyeccion " << (i + 1) << "/" << cantidadInyecciones << endl;
        inyectarOperativo(raiz, listaEquipamiento, turno, inyecciones,n);
    }

    system("pause");
    system("cls");
    imprimirDibujo(turno);
    cout<<endl;
    cout<<endl;
    cambiarColor(n);
    cout << "--- FASE DE COMBATE ---" << endl;
    cout<<endl;
    mostrarArbol(raiz);
    
    if (raiz == NULL) {
        cambiarColor(8);
        cout << "> El ciberespacio esta vacio. No hay conflictos." << endl;
    } else {
        cout<<endl;
        
        Combate(raiz, raiz,0,n);
        
        cambiarColor(n);
        cout<<endl;
        cout<<endl;
        cout << "--- ESTADO FINAL ---" << endl;
        cout<<endl;
        mostrarArbol(raiz);

    }

    //cambio de turno
    if (turno==1) {
        turno=2;
    }
    else {
        turno=1;
    }
    system("pause");
    system("cls");
}


//-----------------------------------------------------------------------------------------------------------
//----------------------------------    OPCIONES MENU      --------------------------------------------------
//-----------------------------------------------------------------------------------------------------------
//OPCION PARA JUGAR
void opcionJugar(NodoB4* &raiz, NodoEquipamiento* listaEquipamiento) {
    bool repetir = true;
    cambiarColor(13);
    puntosSuspensivos("-> Sorteando bando de inicio");
    cout << endl;
    
    static std::mt19937 gen(std::random_device{}() ^ 
                            (static_cast<unsigned int>(std::time(0)) + 
                             static_cast<unsigned int>(std::clock()))); 
    std::uniform_int_distribution<> distr(1, 2);
    
    int turno_actual = distr(gen);
    
    if (turno_actual == 1) {
        cambiarColor(9); 
        cout << ">>> Comienza la Resistencia Neon" << endl;
    } else {
        cambiarColor(12); 
        cout << ">>> Comienza la Corporacion Omega" << endl;
    }
    cout<<endl;
    system("pause");

    while (repetir == true) {
        string opcionPrecarga;
        cambiarColor(13);
        system("cls");
        cout << "---- ANTES DE EMPEZAR---- " << endl;
        cout << endl;
        cout << "-> Desea cargar operativos genericos desde un archivo?" << endl;
        cambiarColor(8);
        cout << "(Estas inyecciones no se cuentan para el limite global de 60)" << endl;
        cout<<endl;
        cambiarColor(13);
        cout << "1.";
        cambiarColor(15);
        cout<<" Si, cargar operativos      ";
        cambiarColor(13);
        cout<<"2.";
        cambiarColor(15);
        cout<<" No, iniciar guerra"<<endl;
        cout << endl;
        cambiarColor(13);
        cout << "Opcion: ";
        cambiarColor(15);
        cin >> opcionPrecarga;
        cin.ignore();

        if (opcionPrecarga == "1") {
            cargarPersonajes(raiz,turno_actual);
            repetir=false;
        
        } 
        else if (opcionPrecarga == "2") {
            repetir = false;
        } 
        else {
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(8);
            cout << "Opcion invalida. Ingrese 1 o 2." << endl;
            cambiarColor(15);
            system("pause");
            cout<<endl;
        }
    }
    system("pause");

    system("cls");

    bool terminarJuego = false;
    int cont_turnos = 1;
    
    // Variables para el control de dominio 
    int turnosDominioNeon = 0;
    int turnosDominioOmega = 0;
    int inyectados=0;

    while (terminarJuego == false) {
        // Ejecutamos el turno, pasando la variable por referencia para que el bando cambie automáticamente
        Turno(raiz, turno_actual, inyectados, listaEquipamiento);
        
        // Verificación de victoria (solo después del primer ciclo de inyecciones)
        if (cont_turnos > 1) { 
            terminarJuego = verificarVictoria(raiz, inyectados, turnosDominioNeon, turnosDominioOmega);
        }
        
        cont_turnos++;
    }

    // El juego ha terminado
    cambiarColor(14);
    cout << "Gracias por jugar! " << endl;
    cambiarColor(15);
    system("pause");
}




//OPCION PARA MOSTRAR EQUIPAMIENTO
void opcionMostrarListaEquip(NodoEquipamiento* cabeza) {
    cambiarColor(13);
    cout << " ---- LISTA EQUIPAMIENTO ---- " << endl;
    cout << endl;

    cambiarColor(13);
    cout << "---- ESCUDOS ---- " << endl;
    cambiarColor(15);
    
    bool hayEscudos = false;
    NodoEquipamiento* auxE = cabeza;
    int contadorEscudos = 0; // <-- Nuevo contador

    while (auxE != NULL) {
        if (auxE->tipo == 1) {
            hayEscudos = true;
            cambiarColor(13); cout << "["; cambiarColor(15);
            cout << "(ID: " << auxE->id << ") " << auxE->nombre << " | Absorcion: " << auxE->dano_absorcion;
            cambiarColor(13); cout << "]";
            
            contadorEscudos++; // Sumamos al imprimir uno
            
            // Si ya imprimimos 3, saltamos de linea y reiniciamos
            if (contadorEscudos == 3) {
                cout << endl;
                contadorEscudos = 0;
            } else {
                // Si no, solo dejamos un espacio para el siguiente
                cout << "   "; 
            }
        }
        auxE = auxE->siguiente;
    }
    
    // Si la ultima linea no se completo con 3, forzamos el salto de linea
    if (contadorEscudos != 0) {
        cout << endl;
    }
    
    if (hayEscudos == false) {
        cambiarColor(13); cout << "["; cambiarColor(15); cout << "No hay escudos registrados"; cambiarColor(13); cout << "]" << endl;
    }
    cout << endl;

    cambiarColor(13);
    cout << " --- ARMAS ---- " << endl;
    cambiarColor(15);
    
    bool hayArmas = false;
    NodoEquipamiento* auxA = cabeza;
    int contadorArmas = 0; // <-- Nuevo contador

    while (auxA != NULL) {
        if (auxA->tipo == 2) {
            hayArmas = true;
            cambiarColor(13); cout << "["; cambiarColor(15);
            cout << "(ID: " << auxA->id << ") " << auxA->nombre << " | Dano: " << auxA->dano_absorcion;
            cambiarColor(13); cout << "]";
            
            contadorArmas++; // Sumamos al imprimir una
            
            // Si ya imprimimos 3, saltamos de linea y reiniciamos
            if (contadorArmas == 3) {
                cout << endl;
                contadorArmas = 0;
            } else {
                // Si no, solo dejamos un espacio para la siguiente
                cout << "   "; 
            }
        }
        auxA = auxA->siguiente;
    }
    
    // Si la ultima linea no se completo con 3, forzamos el salto de linea
    if (contadorArmas != 0) {
        cout << endl;
    }
    
    if (hayArmas == false) {
        cambiarColor(13); cout << "["; cambiarColor(15); cout << "No hay armas registradas"; cambiarColor(13); cout << "]" << endl;
    }
    cout << endl;
    cambiarColor(15);
}




//OPCION CARGAR EQUIPAMIENTP
void opcionCargarEquip(NodoEquipamiento* &listaEquipamiento) {
    bool repetir = true;
    string opcion;

    
    cambiarColor(13);
    cout << " ---- CARGA DE EQUIPAMIENTO ---- " << endl;
    cout << endl;
    cout << "-> Selecciona el tipo de equipamiento a importar desde un archivo:" << endl;
    cambiarColor(8);
    cout << "(1. Escudos    2. Armas)" << endl;
    cambiarColor(13);
    cout << endl;
    cout << "Opcion: ";
    cambiarColor(15);
    cin >> opcion;
    cout<<endl;

    if (opcion == "1") {
        cargarEquipamiento(listaEquipamiento, 1);
        repetir = false; 
    } 
    else if (opcion == "2") {
        cargarEquipamiento(listaEquipamiento, 2);
        repetir = false; 
    } 
    else {
        cambiarColor(4); cout << "! ERROR: "; cambiarColor(8);
        cout << "Selecciona una opcion valida. Intenta de nuevo" << endl;
        cambiarColor(15);
        system("pause");
        return;
    }
}




//OPCION CREAR EQUIPAMIENTO
void opcionCrearEquip(NodoEquipamiento* &cabeza) {
    cout<<endl;
    cambiarColor(13);
    cout << " ---- CREAR NUEVO EQUIPAMIENTO ---- " << endl;
    cout << endl;

    // Generar ID Artificialmente (Busca el mayor y suma 1)
    int nuevoId = 1;
    NodoEquipamiento* buscador = cabeza;
    while (buscador != NULL) {
        if (buscador->id >= nuevoId) {
            nuevoId = buscador->id + 1;
        }
        buscador = buscador->siguiente;
    }

    bool repetir = true;
    int tipo = 0, dano_abs = 0, costo = 0;
    string nombre;

    // TIPO
    while (repetir == true) {
        string strTipo;
        cambiarColor(13);
        cout << "-> Selecciona el tipo de equipamiento" << endl; 
        cambiarColor(8);
        cout << "(1. Escudo     2. Arma)" << endl;
        cambiarColor(15);
        cin >> strTipo;
        cin.ignore();

        if (strTipo == "1") {
            tipo = 1;
            repetir = false;
        } else if (strTipo == "2") {
            tipo = 2;
            repetir = false;
        } else {
            cout << endl;
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(8);
            cout << "Introduce un tipo valido (1 o 2). Intenta de nuevo." << endl;
            cout << endl;
        }
    }

    // NOMBRE
    cout<<endl;
    cambiarColor(13);
    cout << "-> Ingrese el nombre del equipamiento: ";
    cambiarColor(15);
    getline(cin, nombre);

    // DAÑO / ABSORCIÓN
    repetir = true;
    while (repetir == true) {
        string strValor;
        cout << endl;
        cambiarColor(13);
        if (tipo == 1) cout << "-> Ingrese la capacidad de absorcion del escudo ";
        else cout << "-> Ingrese el dano base del arma ";
        
        cambiarColor(8); cout << "("; cambiarColor(4); cout << "! "; cambiarColor(8); cout << "Debe ser numero entero positivo): ";
        cambiarColor(15);
        cin >> strValor;
        cin.ignore();

        if (esEntero(strValor) == false) { 
            cout << endl;
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(7);
            cout << "El valor debe ser un numero entero. Intenta de nuevo." << endl;
        } else {
            dano_abs = transformarAEntero(strValor);
            repetir = false;
        }
    }

    // COSTO
    repetir = true;
    while (repetir == true) {
        string strCosto;
        cout << endl;
        cambiarColor(13);
        cout << "-> Ingrese el costo de uso en HP ";
        cambiarColor(8); cout << "("; cambiarColor(4); cout << "! "; cambiarColor(8); cout << "Entero positivo, coloca 0 si no tiene): ";
        cambiarColor(15);
        cin >> strCosto;
        cin.ignore();

        if (esEntero(strCosto) == false) { 
            cout << endl;
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(7);
            cout << "El costo debe ser un numero entero. Intenta de nuevo." << endl;
        } else {
            costo = transformarAEntero(strCosto);
            repetir = false;
        }
    }

    // agregarlo a la lista
    agregarEquipamiento(cabeza, nuevoId, nombre, dano_abs, costo, tipo);

    cout << endl;
    cambiarColor(10);
    cout << "-- Equipamiento creado exitosamente. " << endl;
    cambiarColor(15);
    cout << endl;
}




// ACTUALIZAR EQUIPAMIENTO
void opcionActualizarEquip(NodoEquipamiento* cabeza) {
    cout<<endl;
    cambiarColor(13);
    cout << " ---- ACTUALIZAR EQUIPAMIENTO ---- " << endl;
    cout << endl;
    opcionMostrarListaEquip(cabeza);
    cout<<endl;

    if (cabeza == NULL) {
        cambiarColor(4);
        cout << "! ERROR: ";
        cambiarColor(8);
        cout<<" El catalogo esta vacio. Nada que actualizar." << endl;
        cambiarColor(15);
        return;
    }

    int idBuscado;
    string strId;
    cambiarColor(13);
    cout << "-> Ingrese el ID del equipamiento a modificar: ";
    cambiarColor(15);
    cin >> strId;
    cin.ignore();

    if (esEntero(strId) == false) {
        cambiarColor(4); cout << "! ERROR: "; cambiarColor(7); cout << "ID Invalido." << endl; cambiarColor(15);
        system("pause");
        return;
    }
    
    idBuscado = transformarAEntero(strId);
    NodoEquipamiento* aux = cabeza;
    
    while (aux != NULL && aux->id != idBuscado) {
        aux = aux->siguiente;
    }

    if (aux == NULL) {
        cambiarColor(4); cout << "! ERROR: "; cambiarColor(8); cout << "No existe ningun equipamiento con el ID " << idBuscado << "." << endl; cambiarColor(15);
        system("pause");
        return;
    }

    // SI LO ENCUENTRA, SE PREGUNTAN LOS NUEVOS DATOS
    cambiarColor(10);
    cout << "-- Equipamiento encontrado: " << aux->nombre << ". Ingresa sus nuevos datos." << endl;
    cout << endl;

    bool repetir = true;

    // TIPO
    while (repetir == true) {
        string strTipo;
        cambiarColor(13);
        cout << "-> Selecciona el nuevo tipo" << endl; 
        cambiarColor(8);
        cout << "(1. Escudo     2. Arma) " << endl;
        cambiarColor(15);
        cin >> strTipo;
        cin.ignore();

        if (strTipo == "1") { aux->tipo = 1; repetir = false; } 
        else if (strTipo == "2") { aux->tipo = 2; repetir = false; } 
        else {
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(7); cout << "Introduce un tipo valido." << endl << endl;
        }
    }

    // NOMBRE
    cambiarColor(13);
    cout << "-> Ingrese el nuevo nombre: ";
    cambiarColor(15);
    getline(cin, aux->nombre);

    // DAÑO / ABSORCIÓN
    repetir = true;
    while (repetir == true) {
        string strValor;
        cout << endl;
        cambiarColor(13);
        if (aux->tipo == 1) cout << "-> Ingrese la nueva absorcion ";
        else cout << "-> Ingrese el nuevo dano ";
        cambiarColor(15);
        cin >> strValor;
        cin.ignore();

        if (esEntero(strValor) == false) { 
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(7); cout << "Debe ser numero entero." << endl;
        } else {
            aux->dano_absorcion = transformarAEntero(strValor);
            repetir = false;
        }
    }

    // COSTO
    repetir = true;
    while (repetir == true) {
        string strCosto;
        cout << endl;
        cambiarColor(13);
        cout << "-> Ingrese el nuevo costo de uso (0 si no tiene): ";
        cambiarColor(15);
        cin >> strCosto;
        cin.ignore();

        if (esEntero(strCosto) == false) { 
            cambiarColor(4); cout << "! ERROR: "; cambiarColor(7); cout << "Debe ser numero entero." << endl;
        } else {
            if ((transformarAEntero(strCosto))<0) {
                cambiarColor(4); cout << "! ERROR: "; cambiarColor(7); cout << "Debe ser numero positivo." << endl;
            }
            else {
                aux->costo = transformarAEntero(strCosto);
                repetir = false;
            }
        }
    }

    cout << endl;
    cambiarColor(10);
    cout << "-- Equipamiento actualizado con exito." << endl;
    cambiarColor(15);
    system("pause");
}



// ELIMINAR EQUIPAMIENTO
void opcionEliminarEquip(NodoEquipamiento* &cabeza) {
    cout<<endl;
    cambiarColor(13);
    cout << "---- ELIMINAR EQUIPAMIENTO ---- " << endl;
    cout << endl;

    opcionMostrarListaEquip(cabeza);
    cout<<endl;

    if (cabeza == NULL) {
        cambiarColor(4);
        cout << "! ERROR: ";
        cambiarColor(8);
        cout<<"El catalogo esta vacio. No hay nada que borrar." << endl;
        cambiarColor(15);
        system("pause");
        return;
    }

    string strId;
    cambiarColor(13);
    cout << "-> Ingrese el ID del equipamiento a eliminar: ";
    cambiarColor(15);
    cin >> strId;
    cin.ignore();

    if (esEntero(strId) == false) {
        cambiarColor(4); cout << "! ERROR: "; cambiarColor(7); cout << "ID Invalido." << endl; cambiarColor(15);
        system("pause");
        return;
    }
    
    int idBuscado = transformarAEntero(strId);
    
    NodoEquipamiento* aux = cabeza;
    NodoEquipamiento* anterior = NULL;

    // Buscar el nodo y mantener el rastro del anterior
    while (aux != NULL && aux->id != idBuscado) {
        anterior = aux;
        aux = aux->siguiente;
    }

    // Si no se encontró
    if (aux == NULL) {
        cambiarColor(4); cout << "! ERROR: "; cambiarColor(8); cout << "No existe ningun equipamiento con el ID " << idBuscado << "." << endl; cambiarColor(15);
        system("pause");
        return;
    }

    if (anterior == NULL) {
        cabeza = aux->siguiente;
    } else {
        
        anterior->siguiente = aux->siguiente;
    }

    string nombreBorrado = aux->nombre;
    delete aux; // Liberar memoria

    cout << endl;
    cambiarColor(10);
    cout << "-- El equipamiento ha sido eliminado con exito." << endl;
    cambiarColor(15);
    system("pause");
}


//-----------------------------------------------------------------------------------------------------------
//----------------------------------     PROGRAMA PRINCIPAL      --------------------------------------------
//-----------------------------------------------------------------------------------------------------------
int main() {
    NodoB4* raiz=NULL;
    NodoEquipamiento* listaEquipamiento= cargarEquipamientoBase(); //se carga la lista base de equipamiento
    srand(time(NULL)); //para randomizar

    bool repetir=true;
    while (repetir==true) {
        system("cls"); //limpiar pantalla
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8); //para que se imprima bien el ascii art

        cambiarColor(14);
        cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
        cout << "⠀⠀⠀⠀⠀⠈⣦⣀⠀⣰⣧⢀⣴⡇⠀⠀⢸⣦⡀⣼⣆⠀⣀⣴⠁⠀⠀⠀⠀⠀" << endl;

        cambiarColor(12);
        cout << "⠀⠀⠀⠀⠰⣤⣜⣿⣿⣿⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⣿⣿⣿⣣⣤⠆⠀⠀⠀⠀" << endl;
        cout << "⠀⠀⠀⠀⢀⣹⣿⣿⠀";
        cambiarColor(9); cout << "⣤⣤⣤⡄⢠⣤⣤⡄⢠⣤⣤⣤";
        cambiarColor(12); cout << "⠀⣿⣿⣏⡀⠀⠀⠀⠀" << endl;

        cambiarColor(9);
        cout << "⠀⠀⠐⠚⠛⠛⠻⢿⣀⣿⣿⣿⣧⣼⣿⣿⣧⣼⣿⣿⣿⣀⡿⠟⠛⠛⠓⠂⠀⠀" << endl;
        cout << "⠀⠀⠀⠀⠀⠀⢠⡟⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⢻⡄⠀⠀⠀⠀⠀⠀" << endl;
        cout << "⠀⠀⠀⡀⠀⢀⣿⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣿⡀⠀⢀⠀⠀⠀" << endl;
        cout << "⠀⠐⢿⡿⠗⠊⢁⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⡈⠑⠺⢿⡿⠂⠀" << endl;
        cout << "⠀⠀⠀⠀⠺⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠗⠀⠀⠀⠀" << endl;

        cout << "⠀⠀⢸⣿⢷⣦⣌⡙⠛⠿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠛⢋⣡⣴⡾⣿⡇⠀⠀" << endl;
        cout << "⠀⠀⣿⠇⠀⠀⠈⢹⣷⣦⠀";
        cambiarColor(8); cout << "⣤⣤⣤⣤⣤⣤⣤⣤";
        cambiarColor(9); cout << "⠀⣴⣾⡏⠁⠀⠀⠸⣿⠀⠀" << endl;
        cout << "⠀⠀⣿⣶⣶⣶⣶⣾⣿⡿⠀";
        cambiarColor(8); cout << "⠛⠛⠛⠛⠛⠛⠛⠛";
        cambiarColor(9); cout << "⠀⢿⣿⣷⣶⣶⣶⣶⣿⠀⠀" << endl;
        cambiarColor(8);
        cout << "⠀⠀⢹⣷⣤⣤⣤⣼⠟⢡⣾⣿⣿⣿⣿⣿⣿⣿⣿⣷⡌⠻⣧⣤⣤⣤⣾⡏⠀⠀" << endl;
        cout << "⠀⠀⢰⣶⣶⣶⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣶⣶⣶⡆⠀⠀" << endl;
        cout << "⠀⠀⠈⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⠁⠀⠀" << endl;

        cambiarColor(13);
        cout<<endl;
    
        cout << " ==========  CENTRO DE MANDO YGGDRASIL  ==========  " << endl;
        cambiarColor(8);
        cout<<"               Bienvenido, oficial"<<endl;
        cout<<endl;
        cambiarColor(13);
        cout << "1.-";
        cambiarColor(15);
        cout<<" Jugar" << endl;
        cambiarColor(13);
        cout << "2.-";
        cambiarColor(15);
        cout<<" Mostrar Equipamiento" << endl;
        cambiarColor(13);
        cout << "3.-";
        cambiarColor(15);
        cout<<" Cargar Equipamiento desde Archivo" << endl;
        cambiarColor(13);
        cout << "4.-";
        cambiarColor(15);
        cout<<" Crear Equipamiento" << endl;
        cambiarColor(13);
        cout << "5.-";
        cambiarColor(15);
        cout<<" Actualizar Equipamiento" << endl;
        cambiarColor(13);
        cout << "6.-";
        cambiarColor(15);
        cout<<" Eliminar Equipamiento" << endl;
        cambiarColor(13);
        cout << "7.-";
        cambiarColor(15);
        cout<<" Salir" << endl;
        cambiarColor(13);
        cout<<endl;
        cout << "-> Seleccione una opcion: ";
        string opcion;
        cambiarColor(15);
        cin>>opcion;
        cin.ignore();
    
        if (opcion=="1") {
            system("cls");
            opcionJugar(raiz,listaEquipamiento);
        }
        else if (opcion=="2") {
            opcionMostrarListaEquip(listaEquipamiento);
            system("pause");
        }
        else if (opcion=="3") {
            opcionCargarEquip(listaEquipamiento);
        }
        else if (opcion=="4") {
            opcionCrearEquip(listaEquipamiento);
        }
        else if (opcion=="5") {
            opcionActualizarEquip(listaEquipamiento);
        }
        else if (opcion=="6") {
            opcionEliminarEquip(listaEquipamiento);
        }
        else if (opcion=="5") {
            cambiarColor(13);
            puntosSuspensivos("Destruyendo sistema");
            cout<<endl;
            cout<<"Nos vemos pronto. Gracias por jugar";
            destruirArbol(raiz);//se libera toda la memoria
            repetir=false;
        }
        else {
            cout<<endl;
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"Ingrese una opcion del menu";
            cout<<endl; 
            system("pause");
        }

    }

    return 0;
}