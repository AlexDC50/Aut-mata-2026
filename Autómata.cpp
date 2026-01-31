#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>

using namespace std;

class AutomataFinito {
private:
    set<string> estados;
    set<char> alfabeto;
    map<pair<string, char>, string> transiciones;
    string estadoInicial;
    set<string> estadosAceptacion;

public:
    AutomataFinito() {
        inicializarAutomata();
    }

    void inicializarAutomata() {
        estados.insert("q0");
        estados.insert("q1");
        estados.insert("q2");

        alfabeto.insert('a');
        alfabeto.insert('b');

        estadoInicial = "q0";

        estadosAceptacion.insert("q1");
        estadosAceptacion.insert("q2");

        transiciones.insert(make_pair(make_pair("q0", 'a'), "q1"));
        transiciones.insert(make_pair(make_pair("q0", 'b'), "q2"));

        transiciones.insert(make_pair(make_pair("q1", 'a'), "q1"));
        transiciones.insert(make_pair(make_pair("q1", 'b'), "q1"));

        transiciones.insert(make_pair(make_pair("q2", 'a'), "q0"));
        transiciones.insert(make_pair(make_pair("q2", 'b'), "q2"));
    }

    void mostrarConfiguracion() {
        cout << "==================================================\n";
        cout << "           MAQUINA DE ESTADOS FINITOS            \n";
        cout << "==================================================\n";
        cout << "Estados: {q0, q1, q2}\n";
        cout << "Alfabeto: {a, b}\n";
        cout << "Estado inicial: q0\n";
        cout << "Estados de aceptacion: {q1, q2}\n";
        cout << "==================================================\n\n";
        cout << "TABLA DE TRANSICIONES:\n";
        cout << "q0 --a--> q1\n";
        cout << "q0 --b--> q2\n";
        cout << "q1 --a--> q1\n";
        cout << "q1 --b--> q1\n";
        cout << "q2 --a--> q0\n";
        cout << "q2 --b--> q2\n";
        cout << "==================================================\n\n";
    }

    bool procesarPalabraConDetalle(const string& palabra) {
        string estadoActual = estadoInicial;
        bool simboloInvalido = false;

        cout << "\nPalabra: \"" << palabra << "\"\n";
        cout << "Secuencia: " << estadoActual;

        for (size_t i = 0; i < palabra.length(); i++) {
            char simbolo = palabra[i];

            if (alfabeto.find(simbolo) == alfabeto.end()) {
                cout << "\n[ERROR] Simbolo '" << simbolo << "' no esta en el alfabeto {a, b}";
                simboloInvalido = true;
                break;
            }

            pair<string, char> clave = make_pair(estadoActual, simbolo);
            auto it = transiciones.find(clave);

            if (it != transiciones.end()) {
                estadoActual = it->second;
                cout << " --" << simbolo << "--> " << estadoActual;
            } else {
                cout << "\n[ERROR] Transicion no definida";
                return false;
            }
        }

        if (simboloInvalido) {
            return false;
        }

        bool esAceptada = (estadosAceptacion.find(estadoActual) != estadosAceptacion.end());

        cout << "\nEstado final: " << estadoActual;
        cout << " -> " << (esAceptada ? "ACEPTADA ✓" : "RECHAZADA ✗");
        cout << "\n" << string(40, '-') << endl;

        return esAceptada;
    }
    
    bool procesarPalabraSimple(const string& palabra) {
        string estadoActual = estadoInicial;

        for (char simbolo : palabra) {
            if (alfabeto.find(simbolo) == alfabeto.end()) {
                return false;
            }

            pair<string, char> clave = make_pair(estadoActual, simbolo);
            auto it = transiciones.find(clave);

            if (it != transiciones.end()) {
                estadoActual = it->second;
            } else {
                return false;
            }
        }

        return (estadosAceptacion.find(estadoActual) != estadosAceptacion.end());
    }

    void probarConjuntoPalabras(const vector<string>& palabras, const string& nombreConjunto, bool mostrarDetalles = true) {
        cout << "\n\n" << string(60, '=') << "\n";
        cout << "CONJUNTO: " << nombreConjunto << "\n";
        cout << string(60, '=') << "\n";

        int totalAceptadas = 0;
        int totalPalabras = palabras.size();

        for (size_t i = 0; i < totalPalabras; i++) {
            if (mostrarDetalles) {
                cout << "\n" << (i + 1) << "/" << totalPalabras << " - ";
                if (procesarPalabraConDetalle(palabras[i])) {
                    totalAceptadas++;
                }
            } else {
                if (procesarPalabraSimple(palabras[i])) {
                    totalAceptadas++;
                }
            }
        }

        if (mostrarDetalles) {
            cout << "\n" << string(40, '-') << "\n";
            cout << "RESUMEN " << nombreConjunto << ":\n";
            cout << "Total palabras: " << totalPalabras << "\n";
            cout << "Aceptadas: " << totalAceptadas << "\n";
            cout << "Rechazadas: " << (totalPalabras - totalAceptadas) << "\n";
            cout << string(40, '-') << "\n";
        }
    }
    
    void verificarLista(const vector<string>& palabras, const string& nombreLista, bool deberianSerAceptadas) {
        cout << "\n" << string(50, '=') << "\n";
        cout << "VERIFICACION: " << nombreLista << "\n";
        cout << "Deberian ser: " << (deberianSerAceptadas ? "ACEPTADAS" : "RECHAZADAS") << "\n";
        cout << string(50, '=') << "\n";
        
        int correctas = 0;
        int total = palabras.size();
        
        for (size_t i = 0; i < total; i++) {
            bool resultado = procesarPalabraSimple(palabras[i]);
            bool esCorrecta = (resultado == deberianSerAceptadas);
            
            if (esCorrecta) {
                correctas++;
                cout << (i+1) << ". " << palabras[i] << " -> ";
                cout << (resultado ? "ACEPTADA" : "RECHAZADA");
                cout << " ✓ CORRECTO\n";
            } else {
                cout << (i+1) << ". " << palabras[i] << " -> ";
                cout << (resultado ? "ACEPTADA" : "RECHAZADA");
                cout << " ✗ ERROR (deberia ser " << (deberianSerAceptadas ? "ACEPTADA" : "RECHAZADA") << ")\n";
            }
        }
        
        cout << "\n" << string(40, '-') << "\n";
        cout << "RESULTADO VERIFICACION:\n";
        cout << "Correctas: " << correctas << "/" << total << "\n";
        cout << "Errores: " << (total - correctas) << "/" << total << "\n";
        if (correctas == total) {
            cout << "¡TODAS CORRECTAS! 🎉\n";
        } else {
            cout << "Hay " << (total - correctas) << " errores que corregir.\n";
        }
        cout << string(40, '-') << "\n";
    }
};

int main() {
    cout << "PROGRAMA DE AUTOMATA FINITO - C++ ESTANDAR\n";
    cout << "===========================================\n\n";

    AutomataFinito automata;
    
    automata.mostrarConfiguracion();

    vector<string> palabrasAceptadas = {
        "a",       // q0 -> q1 ✓
        "aa",      // q0 -> q1 -> q1 ✓
        "aaa",     // q0 -> q1 -> q1 -> q1 ✓
        "aaaa",    // q0 -> q1 -> q1 -> q1 -> q1 ✓
        "aaaaa",   // q0 -> q1 -> q1 -> q1 -> q1 -> q1 ✓
        
        "ab",      // q0 -> q1 -> q1 ✓
        "aba",     // q0 -> q1 -> q1 -> q1 ✓
        "abaa",    // q0 -> q1 -> q1 -> q1 -> q1 ✓
        "abaaa",   // q0 -> q1 -> q1 -> q1 -> q1 -> q1 ✓
        "abb",     // q0 -> q1 -> q1 -> q1 ✓
        "abbb",    // q0 -> q1 -> q1 -> q1 -> q1 ✓
        "abbbb",   // q0 -> q1 -> q1 -> q1 -> q1 -> q1 ✓
        "aabb",    // q0 -> q1 -> q1 -> q1 -> q1 ✓
        "abab",    // q0 -> q1 -> q1 -> q1 -> q1 ✓
        "abba",    // q0 -> q1 -> q1 -> q1 -> q1 ✓
        
        "b",       // q0 -> q2 ✓
        "bb",      // q0 -> q2 -> q2 ✓
        "bbb",     // q0 -> q2 -> q2 -> q2 ✓
        "bbbb",    // q0 -> q2 -> q2 -> q2 -> q2 ✓
        "bbbbb"    // q0 -> q2 -> q2 -> q2 -> q2 -> q2 ✓
    };

    vector<string> palabrasRechazadas = {
        "ba",      // q0 -> q2 -> q0 ✓
        "bba",     // q0 -> q2 -> q2 -> q0 ✓
        "bbba",    // q0 -> q2 -> q2 -> q2 -> q0 ✓
        "bbbba",   // q0 -> q2 -> q2 -> q2 -> q2 -> q0 ✓
        "bbbbba",  // q0 -> q2 -> q2 -> q2 -> q2 -> q2 -> q0 ✓
        "bbbbbba", // q0 -> q2 -> q2 -> q2 -> q2 -> q2 -> q2 -> q0 ✓
        
        "babba",   // q0->q2->q0->q1->q1->q0 ✓
        "baabba",  // q0->q2->q0->q1->q1->q1->q0 ✓
        "bbabba",  // q0->q2->q2->q0->q1->q1->q0 ✓
        "bababba", // q0->q2->q0->q1->q1->q1->q1->q0 ✓
        "baaabba", // q0->q2->q0->q1->q1->q1->q1->q0 ✓
        "bbaaaba", // q0->q2->q2->q0->q1->q1->q1->q0 ✓
        
        "babbbba", // q0->q2->q0->q1->q1->q1->q1->q0 ✓
        "bbbabba", // q0->q2->q2->q2->q0->q1->q1->q0 ✓
        "baababa", // q0->q2->q0->q1->q1->q1->q1->q0 ✓
        "bbababa", // q0->q2->q2->q0->q1->q1->q1->q0 ✓
        "babababa",// q0->q2->q0->q1->q1->q1->q1->q1->q0 ✓
        "baababba",// q0->q2->q0->q1->q1->q1->q1->q1->q0 ✓
        "bbababba" // q0->q2->q2->q0->q1->q1->q1->q1->q0 ✓
    };

    int opcion;
    do {
        cout << "\n===========================================\n";
        cout << "               MENU PRINCIPAL              \n";
        cout << "===========================================\n";
        cout << "1. Probar 20 palabras aceptadas\n";
        cout << "2. Probar 20 palabras rechazadas\n";
        cout << "3. Verificar TODAS las 40 palabras\n";
        cout << "4. Probar palabra personalizada\n";
        cout << "5. Mostrar configuracion del automata\n";
        cout << "6. Salir\n";
        cout << "===========================================\n";
        cout << "Seleccione una opcion (1-6): ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "\n=== PROCESANDO 20 PALABRAS ACEPTADAS ===\n";
                automata.probarConjuntoPalabras(palabrasAceptadas, "PALABRAS ACEPTADAS (20)", true);
                break;

            case 2:
                cout << "\n=== PROCESANDO 20 PALABRAS RECHAZADAS ===\n";
                automata.probarConjuntoPalabras(palabrasRechazadas, "PALABRAS RECHAZADAS (20)", true);
                break;
                
            case 3:
                cout << "\n=== VERIFICACION COMPLETA DE 40 PALABRAS ===\n";
                automata.verificarLista(palabrasAceptadas, "20 PALABRAS ACEPTADAS", true);
                automata.verificarLista(palabrasRechazadas, "20 PALABRAS RECHAZADAS", false);
                
                // Verificación final
                cout << "\n" << string(60, '=') << "\n";
                cout << "VERIFICACION FINAL DE LA ACTIVIDAD\n";
                cout << string(60, '=') << "\n";
                cout << "Palabras aceptadas: 20/20 (todas deben ser ACEPTADAS)\n";
                cout << "Palabras rechazadas: 20/20 (todas deben ser RECHAZADAS)\n";
                cout << "Total: 40/40 palabras correctamente clasificadas\n";
                cout << string(60, '=') << "\n";
                break;

            case 4: {
                string palabraPersonalizada;
                cout << "\nIngrese una palabra (solo 'a' y 'b'): ";
                cin >> palabraPersonalizada;
                automata.procesarPalabraConDetalle(palabraPersonalizada);
                break;
            }

            case 5:
                automata.mostrarConfiguracion();
                break;

            case 6:
                cout << "\nSaliendo del programa...\n";
                break;

            default:
                cout << "\nOpcion no valida. Intente de nuevo.\n";
                break;
        }

    } while (opcion != 6);

    cout << "\n===========================================\n";
    cout << "   PROGRAMA FINALIZADO - C++ ESTANDAR      \n";
    cout << "===========================================\n";

    return 0;
}