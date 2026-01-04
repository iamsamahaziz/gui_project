# 📊 Analyse des Structures de Données

> Application éducative pour l'analyse et la visualisation des structures de données et algorithmes de tri

[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Language: Python](https://img.shields.io/badge/Language-Python-yellow.svg)](https://www.python.org/)
[![GUI: GTK+](https://img.shields.io/badge/GUI-GTK%2B%203-green.svg)](https://www.gtk.org/)
[![GUI: PyQt6](https://img.shields.io/badge/GUI-PyQt6-brightgreen.svg)](https://www.riverbankcomputing.com/software/pyqt/)

## 🎯 À Propos

Application éducative développée en **deux versions** (C/GTK et Python/PyQt6) pour l'étude des structures de données et algorithmes fondamentaux :

- 🔍 **Analyser** les performances des algorithmes de tri
- 📈 **Visualiser** graphiquement les structures de données
- ⏱️ **Mesurer** les temps d'exécution en nanosecondes
- 🧪 **Expérimenter** avec différents types de données (int, float, char, string)

### Versions

| Version | Langage | Interface | Performance |
|---------|---------|-----------|-------------|
| **C/GTK** | C (C11) | GTK+ 3.24 | ⚡ Très rapide |
| **Python/PyQt6** | Python 3.12 | PyQt6 | 🐍 Rapide |

## ✨ Fonctionnalités

### 7 Modules Complets

1. **Tri Simple** - 4 algorithmes (Bubble, Insertion, Shell, QuickSort)
2. **Comparaison** - Graphiques comparatifs des algorithmes
3. **Courbes de Performance** - Visualisation de la complexité
4. **Listes Chaînées** - Simples et doublement chaînées avec opérations CRUD
5. **Arbres** - BST, AVL, N-aires avec parcours et conversions
6. **Graphes** - Orientés/non-orientés avec Dijkstra, Bellman-Ford, Floyd-Warshall
7. **Aide** - Documentation complète

## 🛠️ Technologies

### Version C
- **Langage** : C (Standard C11)
- **GUI** : GTK+ 3.24.51
- **Graphiques** : Cairo
- **Compilateur** : MinGW GCC 14.2.0

### Version Python
- **Langage** : Python 3.12.7
- **GUI** : PyQt6
- **Graphiques** : Matplotlib
- **Visualisation** : NetworkX

## 🔧 Compilation

### Version C

**Prérequis** : MinGW-w64, GTK+ 3.24+

```bash
# Compilation avec GCC
gcc -o AnalyseTris.exe projet_final_initial.c `pkg-config --cflags --libs gtk+-3.0` -lm

# Avec optimisations
gcc -O3 -o AnalyseTris.exe projet_final_initial.c `pkg-config --cflags --libs gtk+-3.0` -lm
```

### Version Python

**Prérequis** : Python 3.12+

```bash
# Installer les dépendances
pip install PyQt6 matplotlib networkx numpy

# Lancer l'application
python main.py
```

## 🧮 Algorithmes Implémentés

### Algorithmes de Tri

| Algorithme | Complexité Moyenne | Complexité Pire Cas |
|------------|-------------------|---------------------|
| **Bubble Sort** | O(n²) | O(n²) |
| **Insertion Sort** | O(n²) | O(n²) |
| **Shell Sort** | O(n log² n) | O(n²) |
| **QuickSort** | O(n log n) | O(n²) |

### Structures de Données

- **Listes Chaînées** : Simples et doublement chaînées
- **Arbres** : BST (O(log n) moyenne), AVL (O(log n) garanti), N-aires
- **Graphes** : Dijkstra O((V+E) log V), Bellman-Ford O(V×E), Floyd-Warshall O(V³)

## 🚀 Utilisation

1. Lancez l'application (C ou Python)
2. Sélectionnez un module parmi les 7 onglets
3. Choisissez le type de données et les paramètres
4. Générez ou saisissez des données
5. Exécutez et visualisez les résultats

## 📝 Licence

Projet éducatif - Utilisation libre pour l'enseignement et l'apprentissage.

## 👥 Auteur

**Samah AZIZ** - Développement des versions C/GTK et Python/PyQt6

---

<div align="center">

Made with ❤️ for Computer Science Education

</div>
