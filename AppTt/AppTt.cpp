// AppTt.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <string>
#include  <iomanip>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <fstream>
#include "ThreadPoll.h"


std::unordered_map<std::string, std::string> read_conf() {

    std::unordered_map<std::string, std::string> conf;
    std::ifstream if__("conf.txt");
    std::string key, val;
    while (if__ >> key >> val) {
        conf[key] = val;
    }
    return  conf;
}


std::mutex logMutex;
std::vector<std::string> logs;
std::atomic <int> counters(0);

void heavyTask(int id) {
    {
        std::lock_guard<std::mutex> lock(logMutex);
        logs.push_back("Task " + std::to_string(id) + " started");
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    counters++;

    {
        std::lock_guard<std::mutex> lock(logMutex);
        logs.push_back("Task " + std::to_string(id) + " finished");
    }
}

int main()
{
    std::cout << "Hello World!\n";

    ThreadPool pool(4);

    std::set<int> taskSet;
    std::unordered_map<int, std::string> status;

    for (int i = 1; i <= 10; i++) {
        taskSet.insert(i);
        status[i] = "pending";

        pool.enqueue([i, &status]() {
            status[i] = "running";
            heavyTask(i);
            status[i] = "done";
            });
    }

    std::this_thread::sleep_for(std::chrono::seconds(3));

    std::cout << "Completed tasks: " << counters << std::endl;

    std::cout << "\nLogs:\n";
    for (auto& l : logs)
        std::cout << l << std::endl;
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
