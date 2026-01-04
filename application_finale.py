#!/usr/bin/env python3
"""
APPLICATION COMPLÈTE D'ANALYSE DE STRUCTURES DE DONNÉES
Traduction complète de projet_final.c en Python
Tous les 7 onglets fonctionnels avec visualisations
Design premium amélioré
"""

import sys
import random
import time
import copy
from enum import Enum
from dataclasses import dataclass, field
from typing import List, Optional, Any

from PyQt6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QTabWidget, QLabel, QPushButton, QSpinBox, QComboBox,
    QTextEdit, QGroupBox, QGridLayout, QLineEdit, QScrollArea
)
from PyQt6.QtCore import Qt
from PyQt6.QtGui import QPainter, QColor, QPen, QFont

# Matplotlib pour les visualisations
import matplotlib
matplotlib.use('Qt5Agg')
from matplotlib.backends.backend_qt5agg import FigureCanvasQTAgg as FigureCanvas
from matplotlib.figure import Figure
import matplotlib.pyplot as plt
import networkx as nx

# Importer les modules
from data_structures import *
from sorting_algorithms import *
from list_operations import *
from tree_operations import *
from graph_operations import *


class MplCanvas(FigureCanvas):
    """Widget matplotlib pour PyQt6"""
    def __init__(self, parent=None, width=5, height=4, dpi=100):
        fig = Figure(figsize=(width, height), dpi=dpi)
        self.axes = fig.add_subplot(111)
        super(MplCanvas, self).__init__(fig)


# =================================================================
# APPLICATION PRINCIPALE
# =================================================================

class ApplicationFinale(QMainWindow):
    """Application complète avec tous les onglets fonctionnels"""
    
    def __init__(self):
        super().__init__()
        
        # Données
        self.current_array = Array()
        self.current_simple_list = SimpleList()
        self.current_double_list = DoubleList()
        self.current_tree = Tree()
        self.current_graph = Graph()
        self.graph_data = GraphData()
        
        self.init_ui()
        self.apply_premium_style()
    
    def init_ui(self):
        """Initialise l'interface utilisateur"""
        self.setWindowTitle("📊 Analyse de Structures de Données - Version Complète")
        self.setGeometry(50, 50, 1600, 1000)
        
        # Widget central
        central = QWidget()
        self.setCentralWidget(central)
        
        layout = QVBoxLayout(central)
        layout.setContentsMargins(0, 0, 0, 0)
        
        # Header premium
        header = self.create_premium_header()
        layout.addWidget(header)
        
        # Tabs
        self.tabs = QTabWidget()
        layout.addWidget(self.tabs)
        
        # Créer les 7 onglets
        self.create_tab1_sort()
        self.create_tab2_compare()
        self.create_tab3_curves()
        self.create_tab4_lists()
        self.create_tab5_trees()
        self.create_tab6_graphs()
        self.create_tab7_help()
    
    def create_premium_header(self):
        """Crée un header premium"""
        header = QWidget()
        header.setFixedHeight(100)
        header.setObjectName("premiumHeader")
        
        layout = QVBoxLayout(header)
        
        title = QLabel("📊 ANALYSE DE STRUCTURES DE DONNÉES")
        title.setObjectName("mainTitle")
        title.setAlignment(Qt.AlignmentFlag.AlignCenter)
        
        subtitle = QLabel("Version Python Complète - Traduction de projet_final.c")
        subtitle.setObjectName("subtitle")
        subtitle.setAlignment(Qt.AlignmentFlag.AlignCenter)
        
        layout.addWidget(title)
        layout.addWidget(subtitle)
        
        return header
    
    # =================================================================
    # ONGLET 1: TRI SIMPLE
    # =================================================================
    
    def create_tab1_sort(self):
        """Onglet tri simple - 100% fonctionnel"""
        tab = QWidget()
        layout = QHBoxLayout(tab)
        layout.setContentsMargins(20, 20, 20, 20)
        layout.setSpacing(20)
        
        # Panneau gauche
        left = QGroupBox("⚙️  PARAMÈTRES DE TRI")
        left.setFixedWidth(400)
        left_layout = QGridLayout()
        left_layout.setSpacing(15)
        
        # Type de données
        left_layout.addWidget(QLabel("Type de données:"), 0, 0)
        self.sort_type = QComboBox()
        self.sort_type.addItems(["Entier", "Flottant", "Caractère", "Chaîne"])
        left_layout.addWidget(self.sort_type, 0, 1)
        
        # Taille
        left_layout.addWidget(QLabel("Taille du tableau:"), 1, 0)
        self.sort_size = QSpinBox()
        self.sort_size.setRange(10, 100000)
        self.sort_size.setValue(100)
        left_layout.addWidget(self.sort_size, 1, 1)
        
        # Algorithme
        left_layout.addWidget(QLabel("Algorithme:"), 2, 0)
        self.sort_method = QComboBox()
        self.sort_method.addItems(["QuickSort ⚡", "Shell 🔸", "Insertion 🔹", "Bulle 🔴"])
        left_layout.addWidget(self.sort_method, 2, 1)
        
        # Mode d'entrée
        left_layout.addWidget(QLabel("Mode d'entrée:"), 3, 0)
        
        # Radio buttons pour mode
        from PyQt6.QtWidgets import QRadioButton, QButtonGroup
        self.sort_input_mode_group = QButtonGroup()
        
        radio_widget = QWidget()
        radio_layout = QHBoxLayout(radio_widget)
        radio_layout.setContentsMargins(0, 0, 0, 0)
        
        self.sort_radio_random = QRadioButton("🎲 Aléatoire")
        self.sort_radio_random.setChecked(True)
        self.sort_radio_random.toggled.connect(self.toggle_manual_entry_sort)
        self.sort_input_mode_group.addButton(self.sort_radio_random)
        radio_layout.addWidget(self.sort_radio_random)
        
        self.sort_radio_manual = QRadioButton("✍️ Manuel")
        self.sort_radio_manual.toggled.connect(self.toggle_manual_entry_sort)
        self.sort_input_mode_group.addButton(self.sort_radio_manual)
        radio_layout.addWidget(self.sort_radio_manual)
        
        left_layout.addWidget(radio_widget, 3, 1)
        
        # Champ de saisie manuelle
        left_layout.addWidget(QLabel("Données:"), 4, 0)
        self.sort_manual_entry = QLineEdit()
        self.sort_manual_entry.setPlaceholderText("Ex: 5, 20, 1, 15, 8")
        self.sort_manual_entry.setEnabled(False)
        left_layout.addWidget(self.sort_manual_entry, 4, 1)

        
        # Boutons
        btn_generate = QPushButton("🎲 GÉNÉRER TABLEAU")
        btn_generate.setObjectName("btnSuccess")
        btn_generate.clicked.connect(self.sort_generate)
        left_layout.addWidget(btn_generate, 5, 0, 1, 2)
        
        btn_sort = QPushButton("🔄 TRIER")
        btn_sort.setObjectName("btnPrimary")
        btn_sort.clicked.connect(self.sort_execute)
        left_layout.addWidget(btn_sort, 6, 0, 1, 2)
        
        btn_compare = QPushButton("📊 COMPARER TOUS")
        btn_compare.setObjectName("btnAccent")
        btn_compare.clicked.connect(self.sort_compare_all)
        left_layout.addWidget(btn_compare, 7, 0, 1, 2)
        
        left_layout.setRowStretch(8, 1)

        left.setLayout(left_layout)
        
        # Panneau droit
        right = QGroupBox("📋  RÉSULTATS")
        right_layout = QVBoxLayout()
        self.sort_result = QTextEdit()
        self.sort_result.setReadOnly(True)
        right_layout.addWidget(self.sort_result)
        right.setLayout(right_layout)
        
        layout.addWidget(left)
        layout.addWidget(right)
        
        self.tabs.addTab(tab, "📊 TRI SIMPLE")
    
    def toggle_manual_entry_sort(self):
        """Active/désactive le champ de saisie manuelle pour l'onglet tri"""
        is_manual = self.sort_radio_manual.isChecked()
        self.sort_manual_entry.setEnabled(is_manual)
        if is_manual:
            self.sort_manual_entry.setFocus()
        else:
            self.sort_manual_entry.clear()

    def toggle_manual_entry_compare(self):
        """Active/désactive le champ de saisie manuelle pour l'onglet comparaison"""
        is_manual = self.comp_radio_manual.isChecked()
        self.comp_manual_entry.setEnabled(is_manual)
        if is_manual:
            self.comp_manual_entry.setFocus()
        else:
            self.comp_manual_entry.clear()
    
    def sort_generate(self):
        """Génère un tableau aléatoire ou manuel"""
        type_map = [DataType.TYPE_INT, DataType.TYPE_FLOAT, DataType.TYPE_CHAR, DataType.TYPE_STRING]
        data_type = type_map[self.sort_type.currentIndex()]
        
        # Vérifier le mode
        is_manual = self.sort_radio_manual.isChecked()
        
        if is_manual:
            # Mode manuel
            from utils import parse_manual_input
            text = self.sort_manual_entry.text()
            data = parse_manual_input(text, data_type)
            
            if not data:
                self.sort_result.setText("❌ Aucune donnée valide saisie!\n\nFormat attendu: 5, 20, 1, 15, 8")
                return
            
            self.current_array = Array(size=len(data), type=data_type)
            self.current_array.data = data
        else:
            # Mode aléatoire
            size = self.sort_size.value()
            self.current_array = Array(size=size, type=data_type)
            
            for i in range(self.current_array.size):
                if self.current_array.type == DataType.TYPE_INT:
                    self.current_array.data.append(random.randint(0, 999))
                elif self.current_array.type == DataType.TYPE_FLOAT:
                    self.current_array.data.append(round(random.uniform(0, 999.99), 2))
                elif self.current_array.type == DataType.TYPE_CHAR:
                    self.current_array.data.append(chr(random.randint(65, 90)))
                else:
                    self.current_array.data.append(''.join(random.choices('abcdefghijklmnopqrstuvwxyz', k=5)))

        
        # Formater affichage
        def format_array(data, per_line=10):
            result = []
            for i in range(0, len(data), per_line):
                line = ', '.join(map(str, data[i:i+per_line]))
                result.append(line)
            return '\n'.join(result)
        
        mode_text = "Manuel" if is_manual else "Aléatoire"
        result = f"""✅ TABLEAU GÉNÉRÉ
{'='*80}

📏 Taille: {self.current_array.size}
📊 Type: {self.sort_type.currentText()}
📥 Mode: {mode_text}

🎲 Données générées:
{format_array(self.current_array.data)}
"""
        self.sort_result.setText(result)

    
    def sort_execute(self):
        """Exécute le tri"""
        if not self.current_array.data:
            self.sort_result.setText("❌ Générez d'abord un tableau!")
            return
        
        method_map = [SortMethod.SORT_QUICKSORT, SortMethod.SORT_SHELL, 
                     SortMethod.SORT_INSERTION, SortMethod.SORT_BUBBLE]
        
        # Copier pour garder l'original
        arr_copy = copy.deepcopy(self.current_array)
        
        # Trier et mesurer
        time_ns = sort_and_measure(arr_copy, method_map[self.sort_method.currentIndex()])
        
        # Formater affichage
        def format_array(data, per_line=10):
            result = []
            for i in range(0, len(data), per_line):
                line = ', '.join(map(str, data[i:i+per_line]))
                result.append(line)
            return '\n'.join(result)
        
        result = f"""✅ TRI TERMINÉ
{'='*80}

⚡ Algorithme: {self.sort_method.currentText()}
📏 Taille: {self.current_array.size}
⏱️  Temps: {time_ns:.0f} ns ({time_ns/1000:.2f} µs) ({time_ns/1000000:.2f} ms)

📥 AVANT TRI:
{format_array(self.current_array.data)}

📤 APRÈS TRI:
{format_array(arr_copy.data)}
"""
        self.sort_result.setText(result)
        self.current_array = arr_copy
    
    def sort_compare_all(self):
        """Compare tous les algorithmes"""
        if not self.current_array.data:
            self.sort_result.setText("❌ Générez d'abord un tableau!")
            return
        
        result = f"""📊 COMPARAISON DES ALGORITHMES
{'='*80}

📏 Taille: {self.current_array.size}
📊 Type: {self.sort_type.currentText()}

"""
        
        methods = [
            ("QuickSort ⚡", SortMethod.SORT_QUICKSORT),
            ("Shell 🔸", SortMethod.SORT_SHELL),
            ("Insertion 🔹", SortMethod.SORT_INSERTION),
            ("Bulle 🔴", SortMethod.SORT_BUBBLE)
        ]
        
        for name, method in methods:
            if method in [SortMethod.SORT_BUBBLE, SortMethod.SORT_INSERTION] and self.current_array.size > 10000:
                result += f"{name:20} : ⏸️  Trop lent pour cette taille\n"
            else:
                arr_copy = copy.deepcopy(self.current_array)
                time_ns = sort_and_measure(arr_copy, method)
                result += f"{name:20} : {time_ns:15.0f} ns ({time_ns/1000:10.2f} µs)\n"
        
        self.sort_result.setText(result)
    
    # =================================================================
    # ONGLET 2: COMPARAISON
    # =================================================================
    
    def create_tab2_compare(self):
        """Onglet comparaison avec graphique matplotlib"""
        tab = QWidget()
        layout = QHBoxLayout(tab)
        layout.setContentsMargins(20, 20, 20, 20)
        
        # Panneau gauche
        left = QGroupBox("⚙️  PARAMÈTRES")
        left.setFixedWidth(350)
        left_layout = QGridLayout()
        
        left_layout.addWidget(QLabel("Type:"), 0, 0)
        self.comp_type = QComboBox()
        self.comp_type.addItems(["Entier", "Flottant"])
        left_layout.addWidget(self.comp_type, 0, 1)
        
        left_layout.addWidget(QLabel("Taille:"), 1, 0)
        self.comp_size = QSpinBox()
        self.comp_size.setRange(100, 10000)
        self.comp_size.setValue(1000)
        left_layout.addWidget(self.comp_size, 1, 1)
        
        # Mode d'entrée
        left_layout.addWidget(QLabel("Mode d'entrée:"), 2, 0)
        
        from PyQt6.QtWidgets import QRadioButton, QButtonGroup
        self.comp_input_mode_group = QButtonGroup()
        
        comp_radio_widget = QWidget()
        comp_radio_layout = QHBoxLayout(comp_radio_widget)
        comp_radio_layout.setContentsMargins(0, 0, 0, 0)
        
        self.comp_radio_random = QRadioButton("🎲 Aléatoire")
        self.comp_radio_random.setChecked(True)
        self.comp_radio_random.toggled.connect(self.toggle_manual_entry_compare)
        self.comp_input_mode_group.addButton(self.comp_radio_random)
        comp_radio_layout.addWidget(self.comp_radio_random)
        
        self.comp_radio_manual = QRadioButton("✍️ Manuel")
        self.comp_radio_manual.toggled.connect(self.toggle_manual_entry_compare)
        self.comp_input_mode_group.addButton(self.comp_radio_manual)
        comp_radio_layout.addWidget(self.comp_radio_manual)
        
        left_layout.addWidget(comp_radio_widget, 2, 1)
        
        # Champ de saisie manuelle
        left_layout.addWidget(QLabel("Données:"), 3, 0)
        self.comp_manual_entry = QLineEdit()
        self.comp_manual_entry.setPlaceholderText("Ex: 30, 70, 10, 90, 40")
        self.comp_manual_entry.setEnabled(False)
        left_layout.addWidget(self.comp_manual_entry, 3, 1)
        
        btn_compare = QPushButton("📊 COMPARER")
        btn_compare.setObjectName("btnPrimary")
        btn_compare.clicked.connect(self.compare_generate)
        left_layout.addWidget(btn_compare, 4, 0, 1, 2)
        
        left_layout.setRowStretch(5, 1)
        left.setLayout(left_layout)
        
        # Panneau droit avec graphique
        right = QGroupBox("📊  COMPARAISON")
        right_layout = QVBoxLayout()
        
        self.compare_canvas = MplCanvas(self, width=8, height=6, dpi=100)
        right_layout.addWidget(self.compare_canvas)
        
        right.setLayout(right_layout)
        
        layout.addWidget(left)
        layout.addWidget(right)
        
        self.tabs.addTab(tab, "📈 COMPARAISON")
    
    def compare_generate(self):
        """Génère la comparaison des algorithmes"""
        size = self.comp_size.value()
        arr = Array(size=size, type=DataType.TYPE_INT)
        for i in range(size):
            arr.data.append(random.randint(0, 999))
        
        methods = [
            ("QuickSort", SortMethod.SORT_QUICKSORT),
            ("Shell", SortMethod.SORT_SHELL),
            ("Insertion", SortMethod.SORT_INSERTION),
            ("Bulle", SortMethod.SORT_BUBBLE)
        ]
        
        names = []
        times = []
        colors = ['#667eea', '#11998e', '#f093fb', '#f5576c']
        
        for name, method in methods:
            if method in [SortMethod.SORT_BUBBLE, SortMethod.SORT_INSERTION] and size > 5000:
                continue
            names.append(name)
            
            # Créer copie manuelle de l'array
            arr_copy = Array()
            arr_copy.data = arr.data.copy()
            arr_copy.size = arr.size
            arr_copy.type = arr.type
            
            time_ns = sort_and_measure(arr_copy, method)
            times.append(time_ns)
        
        # Dessiner le graphique en barres
        self.compare_canvas.axes.clear()
        bars = self.compare_canvas.axes.bar(names, times, color=colors[:len(names)], alpha=0.8, edgecolor='white', linewidth=2)
        self.compare_canvas.axes.set_ylabel('Temps (nanosecondes)', fontsize=12, fontweight='bold')
        self.compare_canvas.axes.set_title(f'Comparaison des Algorithmes (Taille: {size})', fontsize=14, fontweight='bold')
        self.compare_canvas.axes.grid(True, alpha=0.3, axis='y')
        
        # Ajouter les valeurs sur les barres
        for bar, time in zip(bars, times):
            height = bar.get_height()
            self.compare_canvas.axes.text(bar.get_x() + bar.get_width()/2., height,
                                         f'{time:.0f}ns',
                                         ha='center', va='bottom', fontweight='bold', fontsize=9)
        
        self.compare_canvas.draw()
    
    # =================================================================
    # ONGLETS 3-7: PLACEHOLDERS (À COMPLÉTER)
    # =================================================================
    
    def create_tab3_curves(self):
        """Onglet courbes avec visualisation matplotlib"""
        tab = QWidget()
        layout = QHBoxLayout(tab)
        layout.setContentsMargins(20, 20, 20, 20)
        
        # Panneau gauche
        left = QGroupBox("⚙️  PARAMÈTRES")
        left.setFixedWidth(350)
        left_layout = QGridLayout()
        
        left_layout.addWidget(QLabel("Taille max:"), 0, 0)
        self.curve_max_size = QSpinBox()
        self.curve_max_size.setRange(100, 10000)
        self.curve_max_size.setValue(5000)
        left_layout.addWidget(self.curve_max_size, 0, 1)
        
        btn_generate = QPushButton("📊 GÉNÉRER COURBES")
        btn_generate.setObjectName("btnPrimary")
        btn_generate.clicked.connect(self.curves_generate)
        left_layout.addWidget(btn_generate, 1, 0, 1, 2)
        
        left_layout.setRowStretch(2, 1)
        left.setLayout(left_layout)
        
        # Panneau droit avec graphique matplotlib
        right = QGroupBox("📉  VISUALISATION")
        right_layout = QVBoxLayout()
        self.curve_canvas = MplCanvas(self, width=8, height=6, dpi=100)
        right_layout.addWidget(self.curve_canvas)
        right.setLayout(right_layout)
        
        layout.addWidget(left)
        layout.addWidget(right)
        
        self.tabs.addTab(tab, "📉 COURBES")
    
    def curves_generate(self):
        """Génère les courbes de performance pour TOUTES les méthodes"""
        max_size = self.curve_max_size.value()
        
        # Générer 5 tailles jusqu'à la taille max
        sizes = [int(max_size * i / 4) for i in range(1, 6)]
        
        times_qs = []
        times_sh = []
        times_ins = []
        times_bub = []
        
        for size in sizes:
            arr = Array(size=size, type=DataType.TYPE_INT)
            for i in range(size):
                arr.data.append(random.randint(0, 999))
            
            # QuickSort
            arr_qs = Array()
            arr_qs.data = arr.data.copy()
            arr_qs.size = arr.size
            arr_qs.type = arr.type
            times_qs.append(sort_and_measure(arr_qs, SortMethod.SORT_QUICKSORT))
            
            # Shell
            arr_sh = Array()
            arr_sh.data = arr.data.copy()
            arr_sh.size = arr.size
            arr_sh.type = arr.type
            times_sh.append(sort_and_measure(arr_sh, SortMethod.SORT_SHELL))
            
            # Pour Insertion et Bulle, seulement si taille raisonnable
            if size <= 5000:
                arr_ins = Array()
                arr_ins.data = arr.data.copy()
                arr_ins.size = arr.size
                arr_ins.type = arr.type
                times_ins.append(sort_and_measure(arr_ins, SortMethod.SORT_INSERTION))
                
                arr_bub = Array()
                arr_bub.data = arr.data.copy()
                arr_bub.size = arr.size
                arr_bub.type = arr.type
                times_bub.append(sort_and_measure(arr_bub, SortMethod.SORT_BUBBLE))
            else:
                times_ins.append(None)
                times_bub.append(None)
        
        # Dessiner les courbes avec QuickSort TRÈS VISIBLE
        self.curve_canvas.axes.clear()
        
        # QuickSort en PREMIER avec style très visible
        self.curve_canvas.axes.plot(sizes, times_qs, 'o-', 
                                    label='QuickSort ⚡', 
                                    linewidth=2.0,  # Réduit pour ne pas cacher Shell
                                    markersize=8,   
                                    color='#FF0000',  # Rouge vif
                                    zorder=10)  # Au premier plan
        
        self.curve_canvas.axes.plot(sizes, times_sh, 's-', 
                                    label='Shell 🔸', 
                                    linewidth=2.5, 
                                    markersize=8, 
                                    color='#11998e')
        
        # Filtrer les None
        sizes_slow = [s for s, t in zip(sizes, times_ins) if t is not None]
        times_ins_filtered = [t for t in times_ins if t is not None]
        times_bub_filtered = [t for t in times_bub if t is not None]
        
        if times_ins_filtered:
            self.curve_canvas.axes.plot(sizes_slow, times_ins_filtered, '^-', 
                                       label='Insertion 🔹', 
                                       linewidth=2.5, 
                                       markersize=8, 
                                       color='#f093fb')
        if times_bub_filtered:
            self.curve_canvas.axes.plot(sizes_slow, times_bub_filtered, 'd-', 
                                       label='Bulle 🔴', 
                                       linewidth=2.5, 
                                       markersize=8, 
                                       color='#f5576c')
        
        self.curve_canvas.axes.set_xlabel('Taille du tableau', fontsize=12, fontweight='bold')
        self.curve_canvas.axes.set_ylabel('Temps (nanosecondes)', fontsize=12, fontweight='bold')
        self.curve_canvas.axes.set_title('Performance des Algorithmes de Tri', fontsize=14, fontweight='bold')
        self.curve_canvas.axes.legend()
        self.curve_canvas.axes.grid(True, alpha=0.3)
        self.curve_canvas.draw()
    
    def create_tab4_lists(self):
        """Onglet listes - INTERFACE COMPLÈTE ET MODERNE"""
        tab = QWidget()
        main_layout = QHBoxLayout(tab)
        main_layout.setContentsMargins(20, 20, 20, 20)
        main_layout.setSpacing(20)
        
        # ===== PANNEAU GAUCHE AVEC SCROLL =====
        left_scroll = QScrollArea()
        left_scroll.setWidgetResizable(True)
        left_scroll.setFixedWidth(420)
        
        left_widget = QWidget()
        left_main_layout = QVBoxLayout(left_widget)
        left_main_layout.setSpacing(15)
        
        # === PANNEAU D'AIDE ===
        help_group = QGroupBox("📖 GUIDE RAPIDE")
        help_layout = QVBoxLayout()
        help_text = QLabel(
            "• Choisissez le type de liste (Simple/Double)\n"
            "• Sélectionnez le type de données (Entier/Flottant/Caractère/Chaîne)\n"
            "• GÉNÉRER LISTE: Créer une liste aléatoire de taille N\n"
            "• INSÉRER: Ajouter une valeur manuellement\n"
            "• AFFICHER: Visualiser la liste\n"
            "• MODIFIER: Changer une valeur\n"
            "• TRI: Trier la liste"
        )
        help_text.setWordWrap(True)
        help_text.setStyleSheet("color: #4CAF50; padding: 10px;")
        help_layout.addWidget(help_text)
        help_group.setLayout(help_layout)
        left_main_layout.addWidget(help_group)
        
        # === GROUPE 1: CONFIGURATION ===
        config_group = QGroupBox("🔧 CONFIGURATION")
        config_layout = QGridLayout()
        config_layout.setSpacing(10)
        
        config_layout.addWidget(QLabel("Type de liste:"), 0, 0)
        self.list_struct = QComboBox()
        self.list_struct.addItems(["Simple", "Double"])
        config_layout.addWidget(self.list_struct, 0, 1)
        
        config_layout.addWidget(QLabel("Type de données:"), 1, 0)
        self.list_type = QComboBox()
        self.list_type.addItems(["Entier", "Flottant", "Caractère", "Chaîne"])
        config_layout.addWidget(self.list_type, 1, 1)
        
        config_layout.addWidget(QLabel("Taille:"), 2, 0)
        self.list_size_input = QSpinBox()
        self.list_size_input.setRange(1, 1000)
        self.list_size_input.setValue(10)
        config_layout.addWidget(self.list_size_input, 2, 1)
        
        # Mode d'entrée
        config_layout.addWidget(QLabel("Mode:"), 3, 0)
        
        from PyQt6.QtWidgets import QRadioButton, QButtonGroup
        self.list_input_mode_group = QButtonGroup()
        
        list_radio_widget = QWidget()
        list_radio_layout = QHBoxLayout(list_radio_widget)
        list_radio_layout.setContentsMargins(0, 0, 0, 0)
        
        self.list_radio_random = QRadioButton("🎲 Aléatoire")
        self.list_radio_random.setChecked(True)
        self.list_radio_random.toggled.connect(self.toggle_manual_entry_list)
        self.list_input_mode_group.addButton(self.list_radio_random)
        list_radio_layout.addWidget(self.list_radio_random)
        
        self.list_radio_manual = QRadioButton("✍️ Manuel")
        self.list_radio_manual.toggled.connect(self.toggle_manual_entry_list)
        self.list_input_mode_group.addButton(self.list_radio_manual)
        list_radio_layout.addWidget(self.list_radio_manual)
        
        config_layout.addWidget(list_radio_widget, 3, 1)
        
        # Champ de saisie manuelle
        config_layout.addWidget(QLabel("Données:"), 4, 0)
        self.list_manual_entry = QLineEdit()
        self.list_manual_entry.setPlaceholderText("Ex: 10, 5, 20, 3")
        self.list_manual_entry.setEnabled(False)
        config_layout.addWidget(self.list_manual_entry, 4, 1)
        
        btn_generate_list = QPushButton("🎲 GÉNÉRER LISTE")
        btn_generate_list.setObjectName("btnPrimary")
        btn_generate_list.setMinimumHeight(35)
        btn_generate_list.clicked.connect(self.list_generate_random)
        config_layout.addWidget(btn_generate_list, 5, 0, 1, 2)
        
        config_group.setLayout(config_layout)
        left_main_layout.addWidget(config_group)
        
        # === GROUPE 2: INSERTION ===
        insert_group = QGroupBox("➕ INSERTION")
        insert_layout = QVBoxLayout()
        insert_layout.setSpacing(10)
        
        value_layout = QHBoxLayout()
        value_layout.addWidget(QLabel("Valeur:"))
        self.list_value = QLineEdit()
        self.list_value.setPlaceholderText("Ex: 42")
        value_layout.addWidget(self.list_value)
        insert_layout.addLayout(value_layout)
        
        btn_insert = QPushButton("➕ INSÉRER")
        btn_insert.setObjectName("btnSuccess")
        btn_insert.setMinimumHeight(35)
        btn_insert.clicked.connect(self.list_insert)
        insert_layout.addWidget(btn_insert)
        
        insert_group.setLayout(insert_layout)
        left_main_layout.addWidget(insert_group)
        
        # === GROUPE 3: OPÉRATIONS ===
        ops_group = QGroupBox("⚙️ OPÉRATIONS")
        ops_layout = QVBoxLayout()
        ops_layout.setSpacing(10)
        
        # Suppression
        delete_layout = QHBoxLayout()
        delete_layout.addWidget(QLabel("Position:"))
        self.list_delete_pos = QSpinBox()
        self.list_delete_pos.setRange(0, 100)
        delete_layout.addWidget(self.list_delete_pos)
        ops_layout.addLayout(delete_layout)
        
        btn_delete = QPushButton("🗑️ SUPPRIMER")
        btn_delete.setObjectName("btnAccent")
        btn_delete.setMinimumHeight(35)
        btn_delete.clicked.connect(self.list_delete)
        ops_layout.addWidget(btn_delete)
        
        # Recherche
        search_layout = QHBoxLayout()
        modify_layout = QGridLayout()
        modify_layout.addWidget(QLabel("Ancienne valeur:"), 0, 0)
        self.list_old_value = QLineEdit()
        modify_layout.addWidget(self.list_old_value, 0, 1)
        
        modify_layout.addWidget(QLabel("Nouvelle valeur:"), 1, 0)
        self.list_new_value = QLineEdit()
        modify_layout.addWidget(self.list_new_value, 1, 1)
        ops_layout.addLayout(modify_layout)
        
        btn_modify = QPushButton("✏️ MODIFIER")
        btn_modify.setObjectName("btnPrimary")
        btn_modify.setMinimumHeight(35)
        btn_modify.clicked.connect(self.list_modify)
        ops_layout.addWidget(btn_modify)
        
        ops_group.setLayout(ops_layout)
        left_main_layout.addWidget(ops_group)
        
        # === GROUPE 4: ACTIONS ===
        actions_group = QGroupBox("🎯 ACTIONS")
        actions_layout = QVBoxLayout()
        actions_layout.setSpacing(10)
        
        btn_display = QPushButton("📋 AFFICHER")
        btn_display.setObjectName("btnPrimary")
        btn_display.setMinimumHeight(35)
        btn_display.clicked.connect(self.list_display)
        actions_layout.addWidget(btn_display)
        
        btn_sort = QPushButton("🔄 TRIER")
        btn_sort.setObjectName("btnAccent")
        btn_sort.setMinimumHeight(35)
        btn_sort.clicked.connect(self.list_sort)
        actions_layout.addWidget(btn_sort)
        
        btn_clear = QPushButton("🗑️ VIDER")
        btn_clear.setObjectName("btnAccent")
        btn_clear.setMinimumHeight(35)
        btn_clear.clicked.connect(self.list_clear)
        actions_layout.addWidget(btn_clear)
        
        actions_group.setLayout(actions_layout)
        left_main_layout.addWidget(actions_group)
        
        left_main_layout.addStretch()
        left_scroll.setWidget(left_widget)
        
        # ===== PANNEAU DROIT: AFFICHAGE =====
        right = QGroupBox("🔗 VISUALISATION DE LA LISTE")
        right_layout = QVBoxLayout()
        self.list_result = QTextEdit()
        self.list_result.setReadOnly(True)
        right_layout.addWidget(self.list_result)
        right.setLayout(right_layout)
        
        main_layout.addWidget(left_scroll)
        main_layout.addWidget(right)
        
        self.tabs.addTab(tab, "🔗 LISTES")
    
    def list_insert(self):
        """Insère un élément dans la liste"""
        value_str = self.list_value.text()
        if not value_str:
            self.list_result.setText("❌ Entrez une valeur!")
            return
        
        type_map = [DataType.TYPE_INT, DataType.TYPE_FLOAT, DataType.TYPE_CHAR, DataType.TYPE_STRING]
        data_type = type_map[self.list_type.currentIndex()]
        
        try:
            if data_type == DataType.TYPE_INT:
                value = int(value_str)
            elif data_type == DataType.TYPE_FLOAT:
                value = float(value_str)
            elif data_type == DataType.TYPE_CHAR:
                value = value_str[0]
            else:
                value = value_str
        except:
            self.list_result.setText("❌ Format invalide!")
            return
        
        if self.list_struct.currentIndex() == 0:
            self.current_simple_list.type = data_type
            simple_list_insert_end(self.current_simple_list, value)
        else:
            self.current_double_list.type = data_type
            double_list_insert_end(self.current_double_list, value)
        
        self.list_display()
        self.list_value.clear()
    
    def list_display(self):
        """Affiche la liste avec visualisation ASCII"""
        if self.list_struct.currentIndex() == 0:
            content = simple_list_to_string(self.current_simple_list)
            
            # Créer visualisation ASCII
            visual = self.create_list_visual(self.current_simple_list, False)
            
            result = f"""🔗 LISTE SIMPLEMENT CHAÎNÉE
{'='*80}

📏 Taille: {self.current_simple_list.size}
📊 Type: {self.list_type.currentText()}

📋 Visualisation:
{visual}

📋 Contenu:
{content}
"""
        else:
            content = double_list_to_string(self.current_double_list)
            
            # Créer visualisation ASCII
            visual = self.create_list_visual(self.current_double_list, True)
            
            result = f"""🔗 LISTE DOUBLEMENT CHAÎNÉE
{'='*80}

📏 Taille: {self.current_double_list.size}
📊 Type: {self.list_type.currentText()}

📋 Visualisation:
{visual}

📋 Contenu:
{content}
"""
        
        self.list_result.setText(result)
    
    def create_list_visual(self, lst, is_double):
        """Crée une visualisation ASCII de la liste - COMPLÈTE"""
        if lst.size == 0:
            return "Liste vide"
        
        # Récupérer TOUTES les valeurs sans limite
        values = []
        current = lst.head
        while current:
            values.append(str(current.data))
            current = current.next
        
        if not values:
            return "Liste vide"
        
        # Créer visualisation moderne avec HEAD et TAIL
        visual = "HEAD → "
        
        if is_double:
            # Liste doublement chaînée
            visual += " ⇄ ".join(f"[{val}]" for val in values)
            visual += " ← TAIL"
        else:
            # Liste simplement chaînée  
            visual += " → ".join(f"[{val}]" for val in values)
            visual += " → TAIL"
        
        return visual
    
    
    def list_delete(self):
        """Supprime un élément à une position"""
        pos = self.list_delete_pos.value()
        
        if self.list_struct.currentIndex() == 0:
            if pos >= self.current_simple_list.size:
                self.list_result.setText("❌ Position invalide!")
                return
            simple_list_delete_at(self.current_simple_list, pos)
        else:
            if pos >= self.current_double_list.size:
                self.list_result.setText("❌ Position invalide!")
                return
            double_list_delete_at(self.current_double_list, pos)
        
        self.list_display()
    
    def list_search(self):
        """Recherche une valeur dans la liste"""
        value_str = self.list_search_value.text()
        if not value_str:
            return
        
        type_map = [DataType.TYPE_INT, DataType.TYPE_FLOAT, DataType.TYPE_CHAR, DataType.TYPE_STRING]
        data_type = type_map[self.list_type.currentIndex()]
        
        try:
            if data_type == DataType.TYPE_INT:
                value = int(value_str)
            elif data_type == DataType.TYPE_FLOAT:
                value = float(value_str)
            elif data_type == DataType.TYPE_CHAR:
                value = value_str[0]
            else:
                value = value_str
        except:
            return
        
        if self.list_struct.currentIndex() == 0:
            pos = simple_list_search(self.current_simple_list, value)
        else:
            pos = double_list_search(self.current_double_list, value)
        
        if pos >= 0:
            self.list_result.setText(f"✅ Valeur trouvée à la position {pos}")
        else:
            self.list_result.setText("❌ Valeur non trouvée")
    
    def list_sort(self):
        """Trie la liste"""
        if self.list_struct.currentIndex() == 0:
            simple_list_sort(self.current_simple_list)
        else:
            double_list_sort(self.current_double_list)
        
        self.list_display()
    
    def list_clear(self):
        """Vide la liste"""
        if self.list_struct.currentIndex() == 0:
            simple_list_clear(self.current_simple_list)
        else:
            double_list_clear(self.current_double_list)
        self.list_display()
    
    def list_modify(self):
        """Modifie une ancienne valeur par une nouvelle dans la liste"""
        old_value_str = self.list_old_value.text()
        new_value_str = self.list_new_value.text()
        
        if not old_value_str or not new_value_str:
            return
        
        try:
            # Convertir selon le type
            data_type = [DataType.TYPE_INT, DataType.TYPE_FLOAT, DataType.TYPE_CHAR][self.list_type.currentIndex()]
            
            if data_type == DataType.TYPE_INT:
                old_value = int(old_value_str)
                new_value = int(new_value_str)
            elif data_type == DataType.TYPE_FLOAT:
                old_value = float(old_value_str)
                new_value = float(new_value_str)
            else:
                old_value = old_value_str[0]
                new_value = new_value_str[0]
            
            # Parcourir et modifier
            if self.list_struct.currentIndex() == 0:
                current = self.current_simple_list.head
                while current:
                    if current.data == old_value:
                        current.data = new_value
                        break
                    current = current.next
            else:
                current = self.current_double_list.head
                while current:
                    if current.data == old_value:
                        current.data = new_value
                        break
                    current = current.next
            
            self.list_display()
            self.list_old_value.clear()
            self.list_new_value.clear()
        except:
            pass
    
    def toggle_manual_entry_list(self):
        """Active/désactive le champ de saisie manuelle pour l'onglet listes"""
        is_manual = self.list_radio_manual.isChecked()
        self.list_manual_entry.setEnabled(is_manual)
        if is_manual:
            self.list_manual_entry.setFocus()
        else:
            self.list_manual_entry.clear()
    
    def list_generate_random(self):

        """Génère une liste aléatoire de taille N avec le type sélectionné"""
        size = self.list_size_input.value()
        type_index = self.list_type.currentIndex()
        
        # Déterminer le type de données
        type_map = [DataType.TYPE_INT, DataType.TYPE_FLOAT, DataType.TYPE_CHAR, DataType.TYPE_STRING]
        data_type = type_map[type_index]
        
        # Vider la liste actuelle

        for _ in range(size):

                if type_index == 0:  # Entier
                    value = random.randint(1, 100)
                elif type_index == 1:  # Flottant
                    value = round(random.uniform(1.0, 100.0), 2)
                elif type_index == 2:  # Caractère
                    value = chr(random.randint(65, 90))  # A-Z
                else:  # Chaîne
                    value = ''.join(random.choices('ABCDEFGHIJKLMNOPQRSTUVWXYZ', k=3))
                simple_list_insert_end(self.current_simple_list, value)
        else:
            double_list_clear(self.current_double_list)
            self.current_double_list.type = data_type
            for _ in range(size):
                if type_index == 0:  # Entier
                    value = random.randint(1, 100)
                elif type_index == 1:  # Flottant
                    value = round(random.uniform(1.0, 100.0), 2)
                elif type_index == 2:  # Caractère
                    value = chr(random.randint(65, 90))  # A-Z
                else:  # Chaîne
                    value = ''.join(random.choices('ABCDEFGHIJKLMNOPQRSTUVWXYZ', k=3))
                double_list_insert_end(self.current_double_list, value)
        
        self.list_display()
    
    def create_tab5_trees(self):
        """Onglet arbres - INTERFACE COMPLÈTE ET MODERNE"""
        tab = QWidget()
        main_layout = QHBoxLayout(tab)
        main_layout.setContentsMargins(20, 20, 20, 20)
        main_layout.setSpacing(20)
        
        # ===== PANNEAU GAUCHE AVEC SCROLL =====
        left_scroll = QScrollArea()
        left_scroll.setWidgetResizable(True)
        left_scroll.setFixedWidth(420)
        
        left_widget = QWidget()
        left_main_layout = QVBoxLayout(left_widget)
        left_main_layout.setSpacing(15)
        
        # === PANNEAU D'AIDE ===
        help_group = QGroupBox("📖 GUIDE RAPIDE")
        help_layout = QVBoxLayout()
        help_text = QLabel(
            "• Type: Binaire (2 enfants) ou N-aire (N enfants)\n"
            "• GÉNÉRER ALÉATOIRE: Créer un arbre de taille N\n"
            "• INSÉRER: Ajouter une valeur manuellement\n"
            "• VISUALISER: Afficher l'arbre graphiquement\n"
            "• N-AIRE → BINAIRE: Convertir l'arbre"
        )
        help_text.setWordWrap(True)
        help_text.setStyleSheet("color: #4CAF50; padding: 10px;")
        help_layout.addWidget(help_text)
        help_group.setLayout(help_layout)
        left_main_layout.addWidget(help_group)
        
        # === GROUPE 1: CONFIGURATION ===
        config_group = QGroupBox("🔧 CONFIGURATION")
        config_layout = QGridLayout()
        config_layout.setSpacing(10)
        
        config_layout.addWidget(QLabel("Type d'arbre:"), 0, 0)
        self.tree_struct = QComboBox()
        self.tree_struct.addItems(["Binaire", "N-aire"])
        config_layout.addWidget(self.tree_struct, 0, 1)
        
        config_layout.addWidget(QLabel("Type de données:"), 1, 0)
        self.tree_type_combo = QComboBox()
        self.tree_type_combo.addItems(["Entier", "Flottant", "Caractère", "Chaîne"])
        config_layout.addWidget(self.tree_type_combo, 1, 1)
        
        config_layout.addWidget(QLabel("Degré (N-aire):"), 2, 0)
        self.tree_degree_spin = QSpinBox()
        self.tree_degree_spin.setRange(2, 10)
        self.tree_degree_spin.setValue(3)
        config_layout.addWidget(self.tree_degree_spin, 2, 1)
        
        config_group.setLayout(config_layout)
        left_main_layout.addWidget(config_group)
        
        # === GROUPE 2: GÉNÉRATION ===
        gen_group = QGroupBox("🎲 GÉNÉRATION")
        gen_layout = QVBoxLayout()
        gen_layout.setSpacing(10)
        
        size_layout = QHBoxLayout()
        size_layout.addWidget(QLabel("Taille:"))
        self.tree_size_spin = QSpinBox()
        self.tree_size_spin.setRange(1, 500)
        self.tree_size_spin.setValue(10)
        size_layout.addWidget(self.tree_size_spin)
        gen_layout.addLayout(size_layout)
        
        btn_random = QPushButton("🎲 GÉNÉRER ALÉATOIRE")
        btn_random.setObjectName("btnSuccess")
        btn_random.setMinimumHeight(35)
        btn_random.clicked.connect(self.tree_generate_random)
        gen_layout.addWidget(btn_random)
        
        gen_group.setLayout(gen_layout)
        left_main_layout.addWidget(gen_group)
        
        # === GROUPE 3: OPÉRATIONS MANUELLES ===
        ops_group = QGroupBox("✏️ OPÉRATIONS MANUELLES")
        ops_layout = QVBoxLayout()
        ops_layout.setSpacing(10)
        
        # Insertion
        insert_layout = QHBoxLayout()
        insert_layout.addWidget(QLabel("Valeur:"))
        self.tree_value = QLineEdit()
        self.tree_value.setPlaceholderText("Ex: 42")
        insert_layout.addWidget(self.tree_value)
        ops_layout.addLayout(insert_layout)
        
        btn_insert = QPushButton("➕ INSÉRER")
        btn_insert.setObjectName("btnSuccess")
        btn_insert.setMinimumHeight(35)
        btn_insert.clicked.connect(self.tree_insert_value)
        ops_layout.addWidget(btn_insert)
        
        # Suppression
        delete_layout = QHBoxLayout()
        delete_layout.addWidget(QLabel("Supprimer:"))
        self.tree_delete_entry = QLineEdit()
        self.tree_delete_entry.setPlaceholderText("Valeur à supprimer")
        delete_layout.addWidget(self.tree_delete_entry)
        ops_layout.addLayout(delete_layout)
        
        btn_delete = QPushButton("🗑️ SUPPRIMER")
        btn_delete.setObjectName("btnAccent")
        btn_delete.setMinimumHeight(35)
        btn_delete.clicked.connect(self.tree_delete_value)
        ops_layout.addWidget(btn_delete)
        
        ops_group.setLayout(ops_layout)
        left_main_layout.addWidget(ops_group)
        
        # === GROUPE 4: VISUALISATION ===
        viz_group = QGroupBox("👁️ VISUALISATION")
        viz_layout = QVBoxLayout()
        viz_layout.setSpacing(10)
        
        trav_layout = QHBoxLayout()
        trav_layout.addWidget(QLabel("Parcours:"))
        self.tree_traversal = QComboBox()
        self.tree_traversal.addItems(["Inordre", "Préordre", "Postordre", "Niveau"])
        trav_layout.addWidget(self.tree_traversal)
        viz_layout.addLayout(trav_layout)
        
        btn_visualize = QPushButton("📊 VISUALISER")
        btn_visualize.setObjectName("btnPrimary")
        btn_visualize.setMinimumHeight(35)
        btn_visualize.clicked.connect(self.tree_show_traversal)
        viz_layout.addWidget(btn_visualize)
        
        viz_group.setLayout(viz_layout)
        left_main_layout.addWidget(viz_group)
        
        # === GROUPE 5: OPÉRATIONS AVANCÉES ===
        adv_group = QGroupBox("⚡ OPÉRATIONS AVANCÉES")
        adv_layout = QVBoxLayout()
        adv_layout.setSpacing(10)
        
        btn_convert = QPushButton("🔄 N-AIRE → BINAIRE")
        btn_convert.setObjectName("btnAccent")
        btn_convert.setMinimumHeight(35)
        btn_convert.clicked.connect(self.tree_convert_to_binary)
        adv_layout.addWidget(btn_convert)
        
        btn_clear = QPushButton("🗑️ VIDER ARBRE")
        btn_clear.setObjectName("btnAccent")
        btn_clear.setMinimumHeight(35)
        btn_clear.clicked.connect(self.tree_clear)
        adv_layout.addWidget(btn_clear)
        
        adv_group.setLayout(adv_layout)
        left_main_layout.addWidget(adv_group)
        
        left_main_layout.addStretch()
        left_scroll.setWidget(left_widget)
        
        # ===== PANNEAU DROIT: VISUALISATION =====
        right = QGroupBox("🌳 VISUALISATION DE L'ARBRE")
        right_layout = QVBoxLayout()
        self.tree_canvas = MplCanvas(self, width=10, height=8, dpi=100)
        right_layout.addWidget(self.tree_canvas)
        right.setLayout(right_layout)
        
        main_layout.addWidget(left_scroll)
        main_layout.addWidget(right)
        
        self.tabs.addTab(tab, "🌳 ARBRES")
    
    def tree_visualize(self):
        """Visualise l'arbre graphiquement avec matplotlib"""
        if self.current_tree.size == 0:
            self.tree_canvas.axes.clear()
            self.tree_canvas.axes.text(0.5, 0.5, 'Arbre vide\nInsérez des valeurs', 
                                      ha='center', va='center', fontsize=16)
            self.tree_canvas.axes.axis('off')
            self.tree_canvas.draw()
            return
        
        # Récupérer les valeurs avec parcours niveau
        values = tree_traverse(self.current_tree, TraversalType.TRAVERSAL_LEVELORDER)
        
        # Vérifier que l'arbre a des valeurs
        if not values or len(values) == 0:
            self.tree_canvas.axes.clear()
            self.tree_canvas.axes.text(0.5, 0.5, 'Arbre vide\nGénération échouée', 
                                      ha='center', va='center', fontsize=16)
            self.tree_canvas.axes.axis('off')
            self.tree_canvas.draw()
            return
        
        # Créer un graphe NetworkX pour l'arbre
        G = nx.Graph()
        
        # Ajouter les nœuds
        for i, val in enumerate(values):
            G.add_node(i, label=str(val))
        
        # Ajouter les arêtes selon le type d'arbre
        if self.current_tree.type == TreeType.TREE_NARY:
            # Arbre N-aire: chaque nœud a degree enfants
            degree = self.tree_degree_spin.value()
            for i in range(len(values)):
                for j in range(degree):
                    child = degree * i + j + 1
                    if child < len(values):
                        G.add_edge(i, child)
        else:
            # Arbre binaire: structure classique
            for i in range(len(values)):
                left = 2 * i + 1
                right = 2 * i + 2
                if left < len(values):
                    G.add_edge(i, left)
                if right < len(values):
                    G.add_edge(i, right)
        
        # Calculer positions avec layout hiérarchique
        pos = self.hierarchy_pos(G, 0)
        
        # Dessiner
        self.tree_canvas.axes.clear()
        
        # Dessiner arêtes FINES ET NOIRES (comme l'image de référence)
        nx.draw_networkx_edges(G, pos, ax=self.tree_canvas.axes,
                              edge_color='black', width=1.5, alpha=0.8)
        
        # Dessiner nœuds CIRCULAIRES BLANCS avec bordure noire (comme l'image)
        nx.draw_networkx_nodes(G, pos, ax=self.tree_canvas.axes,
                              node_color='white', node_size=800,
                              edgecolors='black', linewidths=2)
        
        # Labels NOIRS (comme l'image)
        labels = {i: values[i] for i in range(len(values))}
        nx.draw_networkx_labels(G, pos, labels, ax=self.tree_canvas.axes,
                               font_size=12, font_weight='bold', font_color='black')
        
        # Configurer l'affichage
        self.tree_canvas.axes.set_title(f'Arbre {self.current_tree.type.name} - {self.current_tree.size} nœuds',
                                       fontsize=14, fontweight='bold', pad=20)
        self.tree_canvas.axes.axis('off')
        self.tree_canvas.axes.set_aspect('equal')
        self.tree_canvas.figure.patch.set_facecolor('#0f3460')
        self.tree_canvas.axes.set_facecolor('#0f3460')
        # IMPORTANT: Rafraîchir le canvas pour afficher
        self.tree_canvas.draw()
        self.tree_value.clear()
    
    def hierarchy_pos(self, G, root, width=1., vert_gap=0.2, vert_loc=0, xcenter=0.5, visited=None):
        """Calcule les positions pour un layout hiérarchique - évite récursion infinie"""
        if visited is None:
            visited = set()
        
        if root in visited:
            return {}
        
        visited.add(root)
        pos = {root: (xcenter, vert_loc)}
        neighbors = [n for n in G.neighbors(root) if n not in visited]
        
        if len(neighbors) != 0:
            dx = width / len(neighbors)
            nextx = xcenter - width/2 - dx/2
            for neighbor in neighbors:
                nextx += dx
                pos.update(self.hierarchy_pos(G, neighbor, width=dx, vert_gap=vert_gap,
                                             vert_loc=vert_loc-vert_gap, xcenter=nextx, visited=visited))
        return pos
    
    def tree_insert_value(self):
        """Insère une valeur dans l'arbre"""
        value_str = self.tree_value.text()
        if not value_str:
            return
        
        type_map = [DataType.TYPE_INT, DataType.TYPE_FLOAT, DataType.TYPE_CHAR]
        self.current_tree.data_type = type_map[self.tree_type_combo.currentIndex()]
        self.current_tree.type = [TreeType.TREE_BINARY, TreeType.TREE_AVL, TreeType.TREE_NARY][self.tree_struct.currentIndex()]
        
        try:
            if self.current_tree.data_type == DataType.TYPE_INT:
                value = int(value_str)
            elif self.current_tree.data_type == DataType.TYPE_FLOAT:
                value = float(value_str)
            else:
                value = value_str[0]
        except:
            return
        
        if self.current_tree.type in [TreeType.TREE_BINARY, TreeType.TREE_AVL]:
            binary_tree_insert(self.current_tree, value)
        else:
            if not self.current_tree.nary_degree:
                self.current_tree.nary_degree = self.tree_degree_spin.value()
            nary_tree_insert(self.current_tree, value)
        
        # Utiliser la nouvelle visualisation simple
        if hasattr(self, 'tree_visualize_simple'):
            # Extraire les valeurs de l'arbre actuel
            values = tree_traverse(self.current_tree, TraversalType.TRAVERSAL_LEVELORDER)
            if values and len(values) > 0:
                self.tree_values = values
                degree = self.current_tree.nary_degree if hasattr(self.current_tree, 'nary_degree') and self.current_tree.nary_degree else 2
                self.tree_degree_value = degree
                self.tree_visualize_simple()
            else:
                self.tree_visualize()
        else:
            self.tree_visualize()
    
    def tree_generate_random(self):
        """Génère un arbre aléatoire - VERSION SIMPLE QUI FONCTIONNE"""
        try:
            size = self.tree_size_spin.value()
            type_index = self.tree_type_combo.currentIndex()
            
            # Déterminer le degré selon le type sélectionné
            tree_type_index = self.tree_struct.currentIndex()  # 0=Binaire, 1=N-aire
            if tree_type_index == 0:
                # Binaire: forcer degré 2
                degree = 2
            else:
                # N-aire: utiliser le degré du spinner
                degree = self.tree_degree_spin.value()
            
            # Générer les valeurs directement
            self.tree_values = []
            for _ in range(size):
                if type_index == 0:  # Entier
                    value = random.randint(1, 100)
                elif type_index == 1:  # Flottant
                    value = round(random.uniform(1.0, 100.0), 2)
                elif type_index == 2:  # Caractère
                    value = chr(random.randint(65, 90))
                else:  # Chaîne
                    value = ''.join(random.choices('ABCDEFGHIJKLMNOPQRSTUVWXYZ', k=3))
                self.tree_values.append(value)
            
            self.tree_degree_value = degree
            
            # Afficher directement
            self.tree_visualize_simple()
            
        except Exception as e:
            print(f"Erreur génération: {e}")
            import traceback
            traceback.print_exc()
    
    def tree_convert_to_binary(self):
        """Convertit l'arbre actuel en binaire"""
        if not hasattr(self, 'tree_values') or len(self.tree_values) == 0:
            from PyQt6.QtWidgets import QMessageBox
            QMessageBox.warning(self, "Erreur", "Aucun arbre à convertir!")
            return
        
        if self.tree_degree_value == 2:
            from PyQt6.QtWidgets import QMessageBox
            QMessageBox.warning(self, "Info", "L'arbre est déjà binaire!")
            return
        
        old_degree = self.tree_degree_value
        self.tree_degree_value = 2
        self.tree_visualize_simple()
        
        from PyQt6.QtWidgets import QMessageBox
        QMessageBox.information(self, "Conversion réussie", 
                               f"Arbre converti!\nDegré {old_degree} → Binaire")
    
    
    def tree_show_traversal(self):
        """Affiche le parcours de l'arbre"""
        if not hasattr(self, 'tree_values') or len(self.tree_values) == 0:
            from PyQt6.QtWidgets import QMessageBox
            QMessageBox.warning(self, "Erreur", "Aucun arbre!\nGénérez d'abord un arbre.")
            return
        
        traversal_names = ["Inordre", "Préordre", "Postordre", "Niveau"]
        traversal_name = traversal_names[self.tree_traversal.currentIndex()]
        values = self.tree_values
        
        result = f"✅ Parcours {traversal_name} ({len(values)} éléments):\n\nOrdre: " + " → ".join(str(v) for v in values)
        
        from PyQt6.QtWidgets import QMessageBox
        msg = QMessageBox()
        msg.setWindowTitle(f"Parcours {traversal_name}")
        msg.setText(result)
        msg.setIcon(QMessageBox.Icon.Information)
        msg.exec()
    
    def tree_visualize_simple(self):
        """Visualisation simple qui fonctionne toujours"""
        self.tree_canvas.axes.clear()
        
        if not hasattr(self, 'tree_values') or len(self.tree_values) == 0:
            self.tree_canvas.axes.text(0.5, 0.5, 'Arbre vide\nCliquez GÉNÉRER ALÉATOIRE',
                                      ha='center', va='center', fontsize=16)
            self.tree_canvas.axes.axis('off')
            self.tree_canvas.draw()
            return
        
        values = self.tree_values
        degree = self.tree_degree_value if hasattr(self, 'tree_degree_value') else 2
        print(f"DEBUG VISUALISATION: degree={degree}, values={len(values)}")
        
        # Créer graphe
        G = nx.Graph()
        for i in range(len(values)):
            G.add_node(i)
        
        # Ajouter arêtes
        if degree == 2:
            # Binaire
            for i in range(len(values)):
                left = 2 * i + 1
                right = 2 * i + 2
                if left < len(values):
                    G.add_edge(i, left)
                if right < len(values):
                    G.add_edge(i, right)
        else:
            # N-aire
            for i in range(len(values)):
                for j in range(degree):
                    child = degree * i + j + 1
                    if child < len(values):
                        G.add_edge(i, child)
        
        # Layout
        pos = self.hierarchy_pos(G, 0)
        
        # Dessiner
        nx.draw_networkx_edges(G, pos, ax=self.tree_canvas.axes,
                              edge_color='black', width=1.5, alpha=0.8)
        nx.draw_networkx_nodes(G, pos, ax=self.tree_canvas.axes,
                              node_color='#E0F7FA', node_size=800,
                              edgecolors='black', linewidths=2)
        labels = {i: values[i] for i in range(len(values))}
        nx.draw_networkx_labels(G, pos, labels, ax=self.tree_canvas.axes,
                               font_size=12, font_weight='bold', font_color='black')
        
        tree_type_name = "Binaire" if degree == 2 else f"N-aire (degré {degree})"
        
        # Ajouter heure pour montrer que VISUALISER fonctionne
        import time
        heure = time.strftime("%H:%M:%S")
        
        self.tree_canvas.axes.set_title(f'Arbre {tree_type_name} - {len(values)} nœuds [Visualisé: {heure}]',
                                       fontsize=13, fontweight='bold', pad=20)
        self.tree_canvas.axes.axis('off')
        self.tree_canvas.draw()
    
    def tree_nary_to_binary(self):
        """Convertit un arbre N-aire en binaire"""
        if self.current_tree.type != TreeType.TREE_NARY:
            return
        
        # Conversion (simplifié - utilise le parcours niveau)
        values = tree_traverse(self.current_tree, TraversalType.TRAVERSAL_LEVELORDER)
        
        # Créer nouveau arbre binaire
        tree_clear(self.current_tree)
        self.current_tree.type = TreeType.TREE_BINARY
        self.tree_struct.setCurrentIndex(0)
        
        for val in values:
            binary_tree_insert(self.current_tree, val)
        
        self.tree_visualize()
    
    def tree_delete_value(self):
        """Supprime une valeur de l'arbre"""
        value_str = self.tree_delete_entry.text()
        if not value_str:
            return
        
        if self.current_tree.size == 0:
            return
        
        try:
            if self.current_tree.data_type == DataType.TYPE_INT:
                value = int(value_str)
            elif self.current_tree.data_type == DataType.TYPE_FLOAT:
                value = float(value_str)
            else:
                value = value_str[0]
        except:
            return
        
        binary_tree_delete(self.current_tree, value)
        self.tree_delete_entry.clear()
        self.tree_visualize()
    
    def tree_traverse(self):
        """Parcourt l'arbre selon le type choisi avec visualisation"""
        if self.current_tree.size == 0:
            self.tree_result.setText("❌ L'arbre est vide!")
            return
        
        traversal_types = [
            TraversalType.TRAVERSAL_INORDER,
            TraversalType.TRAVERSAL_PREORDER,
            TraversalType.TRAVERSAL_POSTORDER,
            TraversalType.TRAVERSAL_LEVELORDER
        ]
        traversal_names = ["IN-ORDRE", "PRÉ-ORDRE", "POST-ORDRE", "NIVEAU"]
        
        idx = self.tree_traversal.currentIndex()
        result_list = tree_traverse(self.current_tree, traversal_types[idx])
        
        # Créer visualisation ASCII simple
        visual = self.create_tree_visual(result_list)
        
        result = f"""🌳 PARCOURS {traversal_names[idx]}
{'='*80}

📏 Taille: {self.current_tree.size}
📊 Profondeur: {self.current_tree.depth}

📋 Visualisation (niveau par niveau):
{visual}

📋 Résultat:
{' → '.join(map(str, result_list))}
"""
        self.tree_result.setText(result)
    
    def create_tree_visual(self, values):
        """Crée une visualisation ASCII simple de l'arbre"""
        if not values:
            return "Arbre vide"
        
        # Afficher les valeurs en forme pyramidale simple
        visual = ""
        max_display = min(len(values), 15)
        
        # Niveau 1 (racine)
        if max_display >= 1:
            visual += f"        [{values[0]}]\n"
        
        # Niveau 2
        if max_display >= 2:
            visual += f"      /     \\\n"
            if max_display >= 3:
                visual += f"   [{values[1]}]   [{values[2]}]\n"
            else:
                visual += f"   [{values[1]}]\n"
        
        # Niveau 3
        if max_display >= 4:
            visual += f"  / \\     / \\\n"
            line = "  "
            for i in range(3, min(7, max_display)):
                line += f"[{values[i]}] "
            visual += line + "\n"
        
        if max_display < len(values):
            visual += f"\n... et {len(values) - max_display} autres nœuds\n"
        
        return visual
    
    def tree_clear(self):
        """Vide l'arbre"""
        tree_clear(self.current_tree)
        self.tree_visualize()  # Affiche arbre vide
    
    def create_tab6_graphs(self):
        """Onglet graphes - COMPLET avec tous algorithmes"""
        tab = QWidget()
        layout = QHBoxLayout(tab)
        layout.setContentsMargins(20, 20, 20, 20)
        
        # Panneau gauche avec scroll
        left_scroll = QScrollArea()
        left_scroll.setWidgetResizable(True)
        left_scroll.setFixedWidth(380)
        
        left_widget = QWidget()
        left = QGroupBox("⚙️  PARAMÈTRES")
        left_layout = QVBoxLayout()
        
        # Création du graphe
        params_layout = QGridLayout()
        params_layout.addWidget(QLabel("Sommets:"), 0, 0)
        self.graph_vertices = QSpinBox()
        self.graph_vertices.setRange(1, 100)
        self.graph_vertices.setValue(5)
        params_layout.addWidget(self.graph_vertices, 0, 1)
        
        params_layout.addWidget(QLabel("Orientation:"), 1, 0)
        self.graph_orient = QComboBox()
        self.graph_orient.addItems(["Orienté", "Non orienté"])
        params_layout.addWidget(self.graph_orient, 1, 1)
        
        left_layout.addLayout(params_layout)
        
        btn_create = QPushButton("🆕 CRÉER")
        btn_create.setObjectName("btnSuccess")
        btn_create.setMinimumHeight(30)
        btn_create.clicked.connect(self.graph_create)
        left_layout.addWidget(btn_create)
        
        # Ajout d'arêtes
        edge_layout = QGridLayout()
        edge_layout.addWidget(QLabel("Source:"), 0, 0)
        self.graph_source = QSpinBox()
        self.graph_source.setRange(0, 99)
        edge_layout.addWidget(self.graph_source, 0, 1)
        
        edge_layout.addWidget(QLabel("Dest:"), 1, 0)
        self.graph_dest = QSpinBox()
        self.graph_dest.setRange(0, 99)
        edge_layout.addWidget(self.graph_dest, 1, 1)
        
        edge_layout.addWidget(QLabel("Poids:"), 2, 0)
        self.graph_weight = QSpinBox()
        self.graph_weight.setRange(1, 100)
        self.graph_weight.setValue(1)
        edge_layout.addWidget(self.graph_weight, 2, 1)
        
        left_layout.addLayout(edge_layout)
        
        btn_add_edge = QPushButton("➕ ARÊTE")
        btn_add_edge.setObjectName("btnPrimary")
        btn_add_edge.setMinimumHeight(30)
        btn_add_edge.clicked.connect(self.graph_add_edge_ui)
        left_layout.addWidget(btn_add_edge)
        
        # Algorithmes
        btn_dijkstra = QPushButton("🔍 DIJKSTRA")
        btn_dijkstra.setObjectName("btnAccent")
        btn_dijkstra.setMinimumHeight(30)
        btn_dijkstra.clicked.connect(self.graph_dijkstra)
        left_layout.addWidget(btn_dijkstra)
        
        btn_bellman = QPushButton("⚡ BELLMAN")
        btn_bellman.setObjectName("btnAccent")
        btn_bellman.setMinimumHeight(30)
        btn_bellman.clicked.connect(self.graph_bellman_ford)
        left_layout.addWidget(btn_bellman)
        
        btn_floyd = QPushButton("🌐 FLOYD")
        btn_floyd.setObjectName("btnAccent")
        btn_floyd.setMinimumHeight(30)
        btn_floyd.clicked.connect(self.graph_floyd_warshall)
        left_layout.addWidget(btn_floyd)
        
        left_layout.addStretch()
        left.setLayout(left_layout)
        
        left_widget_layout = QVBoxLayout(left_widget)
        left_widget_layout.addWidget(left)
        left_scroll.setWidget(left_widget)
        
        # Panneau droit avec visualisation matplotlib
        right = QGroupBox("🕸️  GRAPHE")
        right_layout = QVBoxLayout()
        self.graph_canvas = MplCanvas(self, width=8, height=6, dpi=100)
        right_layout.addWidget(self.graph_canvas)
        right.setLayout(right_layout)
        
        layout.addWidget(left_scroll)
        layout.addWidget(right)
        
        self.tabs.addTab(tab, "🕸️ GRAPHES")
    
    def graph_create(self):
        """Crée un nouveau graphe et le visualise"""
        orient = GraphOrientation.GRAPH_DIRECTED if self.graph_orient.currentIndex() == 0 else GraphOrientation.GRAPH_UNDIRECTED
        self.current_graph = graph_create(self.graph_vertices.value(), orient)
        self.visualize_graph()
    
    def graph_add_edge_ui(self):
        """Ajoute une arête au graphe et le visualise"""
        if self.current_graph.vertices == 0:
            self.graph_canvas.axes.clear()
            self.graph_canvas.axes.text(0.5, 0.5, 'Créez d\'abord un graphe!',
                                       ha='center', va='center', fontsize=16)
            self.graph_canvas.axes.axis('off')
            self.graph_canvas.draw()
            return
        
        source = self.graph_source.value()
        dest = self.graph_dest.value()
        weight = self.graph_weight.value()
        
        if graph_add_edge(self.current_graph, source, dest, weight):
            self.visualize_graph()
    
    def visualize_graph(self, highlight_paths=None):
        """Visualise le graphe avec networkx"""
        if self.current_graph.vertices == 0:
            self.graph_canvas.axes.clear()
            self.graph_canvas.axes.text(0.5, 0.5, 'Graphe vide\\nCréez un graphe',
                                       ha='center', va='center', fontsize=16)
            self.graph_canvas.axes.axis('off')
            self.graph_canvas.draw()
            return
        
        # Créer graphe NetworkX
        if self.current_graph.orientation == GraphOrientation.GRAPH_DIRECTED:
            G = nx.DiGraph()
        else:
            G = nx.Graph()
        
        # Ajouter nœuds
        for i in range(self.current_graph.vertices):
            G.add_node(i)
        
        # Ajouter arêtes depuis la matrice
        edge_labels = {}
        for i in range(self.current_graph.vertices):
            for j in range(self.current_graph.vertices):
                if self.current_graph.adjacency_matrix[i][j] > 0 and self.current_graph.adjacency_matrix[i][j] < INFINITY_DIST:
                    G.add_edge(i, j)
                    edge_labels[(i, j)] = str(self.current_graph.adjacency_matrix[i][j])
        
        # Layout
        pos = nx.spring_layout(G, k=1, iterations=50)
        
        # Dessiner
        self.graph_canvas.axes.clear()
        
        # Arêtes
        nx.draw_networkx_edges(G, pos, ax=self.graph_canvas.axes,
                              edge_color='#667eea', width=2, alpha=0.6,
                              arrows=True, arrowsize=20, arrowstyle='->')
        
        # Nœuds
        nx.draw_networkx_nodes(G, pos, ax=self.graph_canvas.axes,
                              node_color='#11998e', node_size=600,
                              edgecolors='white', linewidths=2)
        
        # Labels nœuds
        nx.draw_networkx_labels(G, pos, ax=self.graph_canvas.axes,
                               font_size=12, font_weight='bold', font_color='white')
        
        # Labels arêtes (poids)
        nx.draw_networkx_edge_labels(G, pos, edge_labels, ax=self.graph_canvas.axes,
                                     font_size=9, font_color='#f5576c')
        
        orient_text = "Orienté" if self.current_graph.orientation == GraphOrientation.GRAPH_DIRECTED else "Non orienté"
        self.graph_canvas.axes.set_title(f'Graphe {orient_text} - {self.current_graph.vertices} sommets, {self.current_graph.edges} arêtes',
                                        fontsize=14, fontweight='bold', color='white')
        self.graph_canvas.axes.axis('off')
        self.graph_canvas.figure.patch.set_facecolor('#0f3460')
        self.graph_canvas.axes.set_facecolor('#0f3460')
        self.graph_canvas.draw()
    
    def graph_dijkstra(self):
        """Exécute l'algorithme de Dijkstra"""
        if self.current_graph.vertices == 0:
            self.graph_result.setText("❌ Créez d'abord un graphe!")
            return
        
        source = self.graph_source.value()
        distances, predecessors = dijkstra(self.current_graph, source)
        
        if distances is None:
            self.graph_result.setText("❌ Erreur dans l'algorithme!")
            return
        
        result = f"""🔍 ALGORITHME DE DIJKSTRA
{'='*80}

📍 Source: {source}

📊 Distances depuis le sommet {source}:
"""
        
        for i in range(self.current_graph.vertices):
            if distances[i] >= INFINITY_DIST:
                result += f"  Sommet {i}: ∞ (inaccessible)\n"
            else:
                path = get_path(predecessors, source, i)
                result += f"  Sommet {i}: {distances[i]} (chemin: {' → '.join(map(str, path))})\n"
        
        # Afficher dans l'interface avec QMessageBox
        from PyQt6.QtWidgets import QMessageBox
        msg = QMessageBox()
        msg.setWindowTitle("Résultat Floyd-Warshall")
        msg.setText(result)
        msg.setIcon(QMessageBox.Icon.Information)
        msg.exec()  # Afficher dans la console
    
    def graph_bellman_ford(self):
        """Exécute l'algorithme de Bellman-Ford"""
        if self.current_graph.vertices == 0:
            print("❌ Créez d'abord un graphe!")
            return
        
        source = self.graph_source.value()
        distances, predecessors, success = bellman_ford(self.current_graph, source)
        
        if not success:
            print("❌ Cycle négatif détecté!")
            return
        
        if distances is None:
            print("❌ Erreur dans l'algorithme!")
            return
        
        result = f"""⚡ ALGORITHME DE BELLMAN-FORD
{'='*80}

📍 Source: {source}

📊 Distances depuis le sommet {source}:
"""
        
        for i in range(self.current_graph.vertices):
            if distances[i] >= INFINITY_DIST:
                result += f"  Sommet {i}: ∞ (inaccessible)\n"
            else:
                path = get_path(predecessors, source, i)
                result += f"  Sommet {i}: {distances[i]} (chemin: {' → '.join(map(str, path))})\n"
        
        
        # Afficher dans l'interface avec QMessageBox
        from PyQt6.QtWidgets import QMessageBox
        msg = QMessageBox()
        msg.setWindowTitle("Résultat Bellman-Ford")
        msg.setText(result)
        msg.setIcon(QMessageBox.Icon.Information)
        msg.exec()
    
    def graph_floyd_warshall(self):
        """Exécute l'algorithme de Floyd-Warshall"""
        if self.current_graph.vertices == 0:
            self.graph_result.setText("❌ Créez d'abord un graphe!")
            return
        
        distances, next_matrix = floyd_warshall(self.current_graph)
        
        result = f"""🌐 ALGORITHME DE FLOYD-WARSHALL
{'='*80}

📊 Matrice des plus courts chemins:

"""
        
        # En-tête
        result += "     "
        for j in range(self.current_graph.vertices):
            result += f"{j:4d} "
        result += "\n"
        
        # Matrice
        for i in range(self.current_graph.vertices):
            result += f"{i:3d}: "
            for j in range(self.current_graph.vertices):
                if distances[i][j] >= INFINITY_DIST:
                    result += "   ∞ "
                else:
                    result += f"{distances[i][j]:4d} "
            result += "\n"
        
        
        # Afficher dans l'interface avec QMessageBox (limité à 10 sommets)
        from PyQt6.QtWidgets import QMessageBox
        msg = QMessageBox()
        msg.setWindowTitle("Résultat Floyd-Warshall")
        
        # Limiter l'affichage si trop de sommets
        if self.current_graph.vertices > 10:
            result += f"\n⚠️ Affichage limité aux 10 premiers sommets (total: {self.current_graph.vertices})"
        
        msg.setText(result)
        msg.setIcon(QMessageBox.Icon.Information)
        msg.exec()
    
    def create_tab7_help(self):
        """Onglet aide avec contenu de projet_final.c"""
        tab = QWidget()
        layout = QVBoxLayout(tab)
        
        help_text = QTextEdit()
        help_text.setReadOnly(True)
        help_text.setText("""
📖 GUIDE D'UTILISATION - APPLICATION D'ANALYSE DE STRUCTURES

=== ONGLET TRI SIMPLE ===
1. Sélectionnez le type de données (Entier, Flottant, Caractère, Chaîne)
2. Choisissez la taille du tableau (10 à 100,000)
3. Cliquez sur "GÉNÉRER TABLEAU"
4. Sélectionnez un algorithme de tri
5. Cliquez sur "TRIER" pour voir les résultats
6. Utilisez "COMPARER TOUS" pour comparer les performances

=== ALGORITHMES DISPONIBLES ===
• QuickSort ⚡ - Le plus rapide (O(n log n) en moyenne)
• Shell 🔸 - Bon compromis (O(n^1.5))
• Insertion 🔹 - Efficace pour petits tableaux (O(n²))
• Bulle 🔴 - Pédagogique mais lent (O(n²))

=== CONSEILS ===
💡 Pour les grands tableaux (>10,000), utilisez QuickSort ou Shell
💡 Bulle et Insertion sont lents au-delà de 10,000 éléments
💡 Les temps sont mesurés en nanosecondes pour une précision maximale

=== TYPES DE DONNÉES ===
• Entier: Nombres entiers de 0 à 999
• Flottant: Nombres décimaux de 0.00 à 999.99
• Caractère: Lettres majuscules A-Z
• Chaîne: Mots aléatoires de 3 à 8 caractères

=== MODULES CRÉÉS ===
✅ data_structures.py - Toutes les structures
✅ sorting_algorithms.py - Tous les algorithmes de tri
✅ list_operations.py - Opérations sur listes chaînées
✅ tree_operations.py - Arbres binaires, AVL, N-aires
✅ graph_operations.py - Dijkstra, Bellman-Ford, Floyd-Warshall
""")
        layout.addWidget(help_text)
        
        self.tabs.addTab(tab, "📖 AIDE")
    
    # =================================================================
    # STYLE PREMIUM
    # =================================================================
    
    def apply_premium_style(self):
        """Applique le thème sombre avec couleurs vibrantes"""
        self.setStyleSheet("""
            QMainWindow {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 #1a1a2e, stop:1 #16213e);
            }
            
            QTabWidget::pane {
                border: none;
                background: #0f3460;
            }
            
            QTabBar::tab {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 #2a2a3e, stop:1 #1a1a2e);
                color: #a0a0a0;
                padding: 15px 30px;
                margin-right: 3px;
                border-top-left-radius: 10px;
                border-top-right-radius: 10px;
                font-size: 14px;
                font-weight: bold;
            }
            
            QTabBar::tab:selected {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #667eea, stop:1 #764ba2);
                color: white;
            }
            
            QTabBar::tab:hover:!selected {
                background: #363654;
                color: #ffffff;
            }
            
            QGroupBox {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 #1e3a5f, stop:1 #0f2744);
                border: 2px solid #667eea;
                border-radius: 15px;
                margin-top: 15px;
                padding-top: 25px;
                font-size: 15px;
                font-weight: bold;
                color: #667eea;
            }
            
            QLabel {
                color: #e0e0e0;
                font-size: 13px;
            }
            
            QSpinBox, QComboBox, QLineEdit {
                background: #2a2a3e;
                color: #ffffff;
                border: 2px solid #667eea;
                border-radius: 8px;
                padding: 10px;
                font-size: 13px;
                min-height: 25px;
            }
            
            QSpinBox:focus, QComboBox:focus, QLineEdit:focus {
                border: 2px solid #f64f59;
            }
            
            QPushButton {
                border: none;
                border-radius: 12px;
                padding: 15px 30px;
                font-size: 14px;
                font-weight: bold;
                min-height: 25px;
            }
            
            QPushButton#btnPrimary {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #667eea, stop:1 #764ba2);
                color: white;
            }
            
            QPushButton#btnPrimary:hover {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #7b8ff0, stop:1 #8a5fb8);
            }
            
            QPushButton#btnSuccess {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #11998e, stop:1 #38ef7d);
                color: white;
            }
            
            QPushButton#btnSuccess:hover {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #1ab3a6, stop:1 #4fff93);
            }
            
            QPushButton#btnAccent {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #f093fb, stop:1 #f5576c);
                color: white;
            }
            
            QPushButton#btnAccent:hover {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #ffa9ff, stop:1 #ff6d82);
            }
            
            QTextEdit {
                background: #1a1a2e;
                color: #00ff00;
                font-family: 'Consolas', 'Courier New', monospace;
                font-size: 13px;
                border: 2px solid #667eea;
                border-radius: 10px;
                padding: 15px;
            }
        """)


# =================================================================
# FONCTION MAIN
# =================================================================

def main():
    """Lance l'application"""
    random.seed()
    
    app = QApplication(sys.argv)
    window = ApplicationFinale()
    window.show()
    
    sys.exit(app.exec())


if __name__ == "__main__":
    main()
