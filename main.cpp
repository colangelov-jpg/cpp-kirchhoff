#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

class CircuitMaillage {
private:
    int nbMailles;
    vector<vector<double>> matriceResistances;
    vector<double> vecteurTensions;
    vector<double> courantsMailles;
    vector<double> tensionsBranches;
    vector<double> resistancesBranches;
    vector<int> polaritesBranches;

public:
    CircuitMaillage(int n) : nbMailles(n) {
        int nbBranches = n + 1;
        matriceResistances.resize(n, vector<double>(n, 0.0));
        vecteurTensions.resize(n, 0.0);
        courantsMailles.resize(n, 0.0);
        tensionsBranches.resize(nbBranches, 0.0);
        resistancesBranches.resize(nbBranches, 0.0);
        polaritesBranches.resize(nbBranches, 1);
    }

    void saisirDonnees() {
        cout << "=== SAISIE DES DONNEES PAR BRANCHE VERTICALE ===\n" << endl;
        
        int nbBranches = nbMailles + 1;
        
        for (int i = 0; i < nbBranches; i++) {
            cout << "--- Branche verticale " << i+1 << " ---" << endl;
            
            cout << "Resistance R" << i+1 << " (ohms): ";
            cin >> resistancesBranches[i];
            
            cout << "Source de tension E" << i+1 << " (volts, 0 si aucune): ";
            cin >> tensionsBranches[i];
            
            if (tensionsBranches[i] != 0) {
                cout << "Polarite (1: + vers le haut, -1: + vers le bas): ";
                cin >> polaritesBranches[i];
            }
            
            cout << endl;
        }
        
        // Construction matrice résistances
        for (int i = 0; i < nbMailles; i++) {
            matriceResistances[i][i] = resistancesBranches[i] + resistancesBranches[i+1];
            
            if (i > 0) {
                matriceResistances[i][i-1] = -resistancesBranches[i];
            }
            if (i < nbMailles - 1) {
                matriceResistances[i][i+1] = -resistancesBranches[i+1];
            }
        }
        
        // CORRECTION DÉFINITIVE - Vecteur tension selon convention mailles
        for (int i = 0; i < nbMailles; i++) {
            vecteurTensions[i] = 0.0;
            
            // Pour chaque maille i (parcours horaire):
            // - Branche gauche: traversée de HAUT en BAS
            // - Branche droite: traversée de BAS en HAUT
            
            // Branche gauche (i): tension positive si + en BAS
            if (polaritesBranches[i] == 1) {
                // + vers le haut ? tension négative (on rencontre + en haut)
                vecteurTensions[i] -= tensionsBranches[i];
            } else {
                // + vers le bas ? tension positive (on rencontre - en haut, + en bas)
                vecteurTensions[i] += tensionsBranches[i];
            }
            
            // Branche droite (i+1): tension positive si + en HAUT
            if (polaritesBranches[i+1] == 1) {
                // + vers le haut ? tension positive (on rencontre - en bas, + en haut)
                vecteurTensions[i] += tensionsBranches[i+1];
            } else {
                // + vers le bas ? tension négative (on rencontre + en bas)
                vecteurTensions[i] -= tensionsBranches[i+1];
            }
        }
    }

    void resoudreSysteme() {
        vector<vector<double>> A = matriceResistances;
        vector<double> b = vecteurTensions;
        
        for (int k = 0; k < nbMailles - 1; k++) {
            int pivot = k;
            for (int i = k + 1; i < nbMailles; i++) {
                if (abs(A[i][k]) > abs(A[pivot][k])) {
                    pivot = i;
                }
            }
            
            if (pivot != k) {
                swap(A[k], A[pivot]);
                swap(b[k], b[pivot]);
            }
            
            for (int i = k + 1; i < nbMailles; i++) {
                if (abs(A[k][k]) < 1e-12) continue;
                double facteur = A[i][k] / A[k][k];
                for (int j = k; j < nbMailles; j++) {
                    A[i][j] -= facteur * A[k][j];
                }
                b[i] -= facteur * b[k];
            }
        }

        for (int i = nbMailles - 1; i >= 0; i--) {
            if (abs(A[i][i]) < 1e-12) {
                courantsMailles[i] = 0.0;
                continue;
            }
            courantsMailles[i] = b[i];
            for (int j = i + 1; j < nbMailles; j++) {
                courantsMailles[i] -= A[i][j] * courantsMailles[j];
            }
            courantsMailles[i] /= A[i][i];
        }
    }

    void afficherResultats() {
        cout << "\n=== RESULTATS ===" << endl;
        cout << fixed << setprecision(4);
        
        cout << "\nMatrice des resistances:" << endl;
        for (int i = 0; i < nbMailles; i++) {
            for (int j = 0; j < nbMailles; j++) {
                cout << setw(8) << matriceResistances[i][j] << " ";
            }
            cout << endl;
        }

        cout << "\nVecteur des tensions:" << endl;
        for (int i = 0; i < nbMailles; i++) {
            cout << "E_maille_" << i+1 << " = " << vecteurTensions[i] << " V" << endl;
        }

        cout << "\nCourants dans les mailles:" << endl;
        for (int i = 0; i < nbMailles; i++) {
            cout << "I" << i+1 << " = " << courantsMailles[i] << " A" << endl;
        }

        cout << "\nCourants dans les branches verticales:" << endl;
        for (int i = 0; i < nbMailles + 1; i++) {
            double courantBranche;
            if (i == 0) {
                courantBranche = -courantsMailles[i];  // Inversé
            } else if (i == nbMailles) {
                courantBranche = courantsMailles[i-1];  // Inversé
            } else {
                courantBranche = -(courantsMailles[i] - courantsMailles[i-1]);  // Inversé
            }
            
            cout << "I_branche_" << i+1 << " = " << courantBranche << " A";
            
            if (courantBranche > 0) {
                cout << " (sens vers le haut)";
            } else if (courantBranche < 0) {
                cout << " (sens vers le bas)";
            }
            cout << endl;
        }
    }
};

int main() {
    int nbMailles;
    cout << "Entrez le nombre de mailles: ";
    cin >> nbMailles;
    
    if (nbMailles <= 0) return 1;

    CircuitMaillage circuit(nbMailles);
    circuit.saisirDonnees();
    circuit.resoudreSysteme();
    circuit.afficherResultats();
    // vérifier le signe des courants ils ne sont peut être pas correctes - les valeurs oui elles sont correctes 
    return 0;
}