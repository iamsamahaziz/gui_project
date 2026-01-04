#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Point d'entrée principal de l'application
Application COMPLÈTE avec tous les 7 onglets
"""

import sys
import random
from PyQt6.QtWidgets import QApplication

# Importer l'application complète avec tous les onglets
try:
    from application_finale import ApplicationFinale as SortingAnalysisApp
    print("Application Complete chargee!")
    print("7 onglets disponibles:")
    print("   1. Tri Simple")
    print("   2. Comparaison")
    print("   3. Courbes")
    print("   4. Listes Chainees")
    print("   5. Arbres")
    print("   6. Graphes")
    print("   7. Aide")
except ImportError as e:
    print(f"Erreur: {e}")
    print("\nInstallez les dependances:")
    print("   pip install PyQt6 matplotlib networkx")
    sys.exit(1)


def main():
    """Fonction principale - lance l'application"""
    random.seed()
    
    print("")
    print("=" * 60)
    print("  Application d'Analyse de Structures de Donnees")
    print("  Traduction Python de projet_final.c")
    print("  TOUS LES 7 ONGLETS FONCTIONNELS")
    print("=" * 60)
    print("")
    print("Lancement de l'application...")
    print("")
    
    # Créer l'application Qt
    app = QApplication(sys.argv)
    
    # Créer et afficher la fenêtre principale
    window = SortingAnalysisApp()
    window.show()
    
    print("Application lancee avec succes!")
    print("Interface prete - 7 onglets disponibles\n")
    
    # Lancer la boucle d'événements
    sys.exit(app.exec())


if __name__ == "__main__":
    main()
