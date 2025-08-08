#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>

using namespace std;

//------------------
// ACTIVIDAD I: Primer Hijo
//------------------
void actividad_uno() {
    cout << "ACTIVIDAD I: PRIMER HIJO" << endl;
    
    pid_t proceso_hijo = fork();
    
    if (proceso_hijo == 0) {
        // Código del proceso hijo
        cout << "Hijo - Mi PID: " << getpid() << endl;
        cout << "Hijo - PID de mi padre: " << getppid() << endl;
        cout << "Hijo - Durmiendo por 3 segundos..." << endl;
        sleep(3);
        cout << "Hijo - Terminando..." << endl;
    } 
    else if (proceso_hijo > 0) {
        // Código del proceso padre
        cout << "Padre - Esperando a que termine el hijo..." << endl;
        wait(nullptr);
        cout << "Padre - El hijo ha terminado exitosamente" << endl;
    }
    else {
        cerr << "Error al crear el proceso hijo" << endl;
    }
}

//------------------
// ACTIVIDAD II: Dos hijos, dos tareas
//------------------
void actividad_dos() {
    cout << "ACTIVIDAD II: DOS HIJOS, DOS TAREAS" << endl;
    
    pid_t primer_hijo = fork();
    
    if (primer_hijo == 0) {
        // Primer hijo: cuenta del 1 al 5
        cout << "Hijo 1 - Contando del 1 al 5:" << endl;
        for (int i = 1; i <= 5; i++) {
            cout << "Hijo 1: " << i << endl;
            sleep(1);
        }
        cout << "Hijo 1 - Terminando" << endl;
        exit(0);
    }
    
    pid_t segundo_hijo = fork();
    
    if (segundo_hijo == 0) {
        // Segundo hijo: imprime letras A-E
        cout << "Hijo 2 - Imprimiendo letras A-E:" << endl;
        for (char letra = 'A'; letra <= 'E'; letra++) {
            cout << "Hijo 2: " << letra << endl;
            sleep(1);
        }
        cout << "Hijo 2 - Terminando" << endl;
        exit(0);
    }
    
    // Proceso padre espera a ambos hijos
    cout << "Padre - Esperando a que terminen ambos hijos..." << endl;
    wait(nullptr); // Espera al primer hijo que termine
    wait(nullptr); // Espera al segundo hijo
    cout << "Padre - Ambos hijos han terminado" << endl;
}

//------------------
// ACTIVIDAD III: Jerarquía de procesos {nieto}
//------------------
void actividad_tres() {
    cout << "ACTIVIDAD III: JERARQUIA DE PROCESOS" << endl;
    
    pid_t hijo = fork();
    
    if (hijo == 0) {
        // Proceso hijo
        cout << "Hijo - PID: " << getpid() << ", Padre PID: " << getppid() << endl;
        
        pid_t nieto = fork();
        
        if (nieto == 0) {
            // Proceso nieto
            cout << "Nieto - PID: " << getpid() << ", Padre PID: " << getppid() << endl;
            cout << "Nieto - Durmiendo 2 segundos..." << endl;
            sleep(2);
            cout << "Nieto - Terminando" << endl;
            exit(0);
        }
        else {
            // El hijo espera al nieto
            cout << "Hijo - Esperando al nieto..." << endl;
            wait(nullptr);
            cout << "Hijo - El nieto terminó, ahora termino yo" << endl;
        }
            exit(0);
    }
    else {
        // Proceso padre original
        cout << "Padre - PID: " << getpid() << ", esperando al hijo..." << endl;
        wait(nullptr);
        cout << "Padre - El hijo terminó, jerarquía completa" << endl;
    }
}

//------------------
// ACTIVIDAD IV: Multiprocesamiento y reloj
//------------------
void actividad_cuatro() {
    cout << "ACTIVIDAD IV: MULTIPROCESAMIENTO Y RELOJ" << endl;
    
    for (int i = 1; i <= 3; i++) {
        pid_t hijo = fork();
        
        if (hijo == 0) {
            // Código de cada hijo
            for (int seg = 1; seg <= 3; seg++) {
                cout << "Hijo " << i << " - Segundo " << seg << " (PID: " << getpid() << ")" << endl;
                sleep(1);
            }
            cout << "Hijo " << i << " - Terminando" << endl;
            exit(0);
        }
    }
    
    // El padre NO espera a los hijos
    cout << "Padre - No espero a los hijos, termino inmediatamente" << endl;
    cout << "Padre - Los hijos continúan ejecutándose como huérfanos" << endl;
}

//------------------
// ACTIVIDAD V: Control de procesos zombies
//------------------
void actividad_cinco_sin_wait() {
    cout << "ACTIVIDAD V: SIN WAIT() - CREANDO ZOMBIE" << endl;
    
    pid_t hijo = fork();
    
    if (hijo == 0) {
        // Proceso hijo termina rápidamente
        cout << "Hijo zombie - PID: " << getpid() << endl;
        cout << "Hijo zombie - Terminando rápidamente" << endl;
        exit(0);
    }
    else {
        cout << "Padre - Hijo creado con PID: " << hijo << endl;
        cout << "Padre - Durmiendo 10 segundos SIN hacer wait()" << endl;
        cout << "Padre - Usa 'ps -lf | grep Z' en otra terminal para ver el zombie" << endl;
        sleep(10);
        cout << "Padre - Terminando sin limpiar al hijo zombie" << endl;
    }
}

void actividad_cinco_con_wait() {
    cout << "ACTIVIDAD V: CON WAIT() - EVITANDO ZOMBIE" << endl;
    
    pid_t hijo = fork();
    
    if (hijo == 0) {
        // Proceso hijo termina rápidamente
        cout << "Hijo - PID: " << getpid() << endl;
        cout << "Hijo - Terminando rápidamente" << endl;
        exit(0);
    }
    else {
        cout << "Padre - Hijo creado con PID: " << hijo << endl;
        cout << "Padre - Esperando al hijo con wait()..." << endl;
        wait(nullptr);
        cout << "Padre - Hijo limpiado correctamente, no hay zombie" << endl;
    }
}

//------------------
// ACTIVIDAD VI: Múltiples procesos hijos
//------------------
void actividad_seis() {
    cout << "ACTIVIDAD VI: MULTIPLES PROCESOS HIJOS" << endl;
    
    int num_hijos;
    
    cout << "Ingresa el número de hijos a crear (máximo 10): ";
    cin >> num_hijos;
    
    if (num_hijos > 10) {
        num_hijos = 10;
        cout << "Limitando a 10 hijos máximo" << endl;
    }
    
    // Inicializar generador de números aleatorios
    srand(time(nullptr));
    
    for (int i = 1; i <= num_hijos; i++) {
        pid_t hijo = fork();
        
        if (hijo == 0) {
            // Código de cada hijo
            int tiempo_sleep = 1 + rand() % 5; // Entre 1 y 5 segundos
            cout << "Soy el hijo " << i << " con PID " << getpid() << endl;
            cout << "Hijo " << i << " - Durmiendo " << tiempo_sleep << " segundos" << endl;
            sleep(tiempo_sleep);
            cout << "Hijo " << i << " - Terminando" << endl;
            exit(0);
        }
        else if (hijo < 0) {
            cerr << "Error al crear el hijo " << i << endl;
        }
    }
    
    // El padre espera a todos los hijos
    cout << "Padre - Esperando a que terminen todos los " << num_hijos << " hijos..." << endl;
    
    for (int i = 0; i < num_hijos; i++) {
        int status;
        pid_t hijo_terminado = wait(&status);
        cout << "Padre - Hijo con PID " << hijo_terminado << " ha terminado" << endl;
    }
    
    cout << "Padre - Todos los hijos han terminado." << endl;
}

//------------------
// FUNCIÓN PRINCIPAL CON MENÚ
//------------------
int main() {
    int opcion;
    
    cout << "LABORATORIO 4 - PROGRAMACIÓN DE MICROPROCESADORES" << endl;
    cout << "Universidad del Valle de Guatemala" << endl;
    cout << "CC3086 - Ciclo 2 de 2025" << endl;
    
    do {
        cout << "MENÚ DE ACTIVIDADES" << endl;
        cout << "1. Actividad I: Primer Hijo" << endl;
        cout << "2. Actividad II: Dos hijos, dos tareas" << endl;
        cout << "3. Actividad III: Jerarquía de procesos" << endl;
        cout << "4. Actividad IV: Multiprocesamiento y reloj" << endl;
        cout << "5. Actividad V: Sin wait() - Crear zombie" << endl;
        cout << "6. Actividad V: Con wait() - Evitar zombie" << endl;
        cout << "7. Actividad VI: Múltiples procesos hijos" << endl;
        cout << "0. Salir" << endl;
        cout << "Selecciona una opción: ";
        cin >> opcion;
        
        switch(opcion) {
            case 1:
                actividad_uno();
                break;
            case 2:
                actividad_dos();
                break;
            case 3:
                actividad_tres();
                break;
            case 4:
                actividad_cuatro();
                break;
            case 5:
                actividad_cinco_sin_wait();
                break;
            case 6:
                actividad_cinco_con_wait();
                break;
            case 7:
                actividad_seis();
                break;
            case 0:
                cout << "¡Hasta luego!" << endl;
                break;
            default:
                cout << "Opción inválida" << endl;
        }
    } while(opcion != 0);
    
    return 0;
}
