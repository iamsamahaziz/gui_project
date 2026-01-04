#!/usr/bin/env python3
"""
Structures de données pour l'application d'analyse
Conversion depuis C vers Python
"""

from enum import Enum, auto
from dataclasses import dataclass, field
from typing import List, Any, Optional


# =================================================================
# ÉNUMÉRATIONS
# =================================================================

class DataType(Enum):
    """Types de données supportés"""
    TYPE_INT = 0
    TYPE_FLOAT = 1
    TYPE_CHAR = 2
    TYPE_STRING = 3


class SortMethod(Enum):
    """Méthodes de tri disponibles"""
    SORT_BUBBLE = 0
    SORT_INSERTION = 1
    SORT_SHELL = 2
    SORT_QUICKSORT = 3


class StructureType(Enum):
    """Types de structures de données"""
    STRUCT_ARRAY = 0
    STRUCT_SIMPLE_LIST = 1
    STRUCT_DOUBLE_LIST = 2


class TreeType(Enum):
    """Types d'arbres"""
    TREE_BINARY = 0
    TREE_AVL = 1
    TREE_NARY = 2


class TraversalType(Enum):
    """Types de parcours d'arbres"""
    TRAVERSAL_PREORDER = 0
    TRAVERSAL_INORDER = 1
    TRAVERSAL_POSTORDER = 2
    TRAVERSAL_LEVELORDER = 3


class GraphOrientation(Enum):
    """Orientation des graphes"""
    GRAPH_DIRECTED = 0
    GRAPH_UNDIRECTED = 1


class PathAlgorithm(Enum):
    """Algorithmes de plus court chemin"""
    ALGO_DIJKSTRA = 0
    ALGO_BELLMAN_FORD = 1
    ALGO_FLOYD_WARSHALL = 2


# =================================================================
# STRUCTURES DE DONNÉES - TABLEAUX
# =================================================================

@dataclass
class Array:
    """Tableau dynamique"""
    data: List[Any] = field(default_factory=list)
    size: int = 0
    type: DataType = DataType.TYPE_INT


# =================================================================
# STRUCTURES DE DONNÉES - LISTES CHAÎNÉES
# =================================================================

@dataclass
class SimpleNode:
    """Nœud pour liste simplement chaînée"""
    data: Any = None
    next: Optional['SimpleNode'] = None


@dataclass
class SimpleList:
    """Liste simplement chaînée"""
    head: Optional[SimpleNode] = None
    size: int = 0
    type: DataType = DataType.TYPE_INT


@dataclass
class DoubleNode:
    """Nœud pour liste doublement chaînée"""
    data: Any = None
    next: Optional['DoubleNode'] = None
    prev: Optional['DoubleNode'] = None


@dataclass
class DoubleList:
    """Liste doublement chaînée"""
    head: Optional[DoubleNode] = None
    tail: Optional[DoubleNode] = None
    size: int = 0
    type: DataType = DataType.TYPE_INT


# =================================================================
# STRUCTURES DE DONNÉES - ARBRES
# =================================================================

@dataclass
class BinaryTreeNode:
    """Nœud d'arbre binaire"""
    data: Any = None
    left: Optional['BinaryTreeNode'] = None
    right: Optional['BinaryTreeNode'] = None
    height: int = 0
    balance: int = 0


@dataclass
class NaryTreeNode:
    """Nœud d'arbre N-aire"""
    data: Any = None
    children: List['NaryTreeNode'] = field(default_factory=list)
    child_count: int = 0
    max_children: int = 0


@dataclass
class Tree:
    """Structure d'arbre générique"""
    type: TreeType = TreeType.TREE_BINARY
    size: int = 0
    depth: int = 0
    data_type: DataType = DataType.TYPE_INT
    binary_root: Optional[BinaryTreeNode] = None
    nary_root: Optional[NaryTreeNode] = None
    nary_degree: int = 2


# =================================================================
# STRUCTURES DE DONNÉES - GRAPHES
# =================================================================

MAX_VERTICES = 100
INFINITY_DIST = 999999999


@dataclass
class Graph:
    """Structure de graphe avec matrice d'adjacence"""
    vertices: int = 0
    edges: int = 0
    orientation: GraphOrientation = GraphOrientation.GRAPH_UNDIRECTED
    adjacency_matrix: List[List[int]] = field(default_factory=lambda: [[0]*MAX_VERTICES for _ in range(MAX_VERTICES)])
    vertex_type: DataType = DataType.TYPE_INT
    vertex_labels: List[Any] = field(default_factory=lambda: [None]*MAX_VERTICES)


# =================================================================
# STRUCTURE POUR LES DONNÉES DE GRAPHIQUE
# =================================================================

MAX_POINTS = 15


@dataclass
class GraphData:
    """Données pour les courbes de performance"""
    times: List[List[float]] = field(default_factory=lambda: [[0.0]*MAX_POINTS for _ in range(4)])
    sizes: List[int] = field(default_factory=lambda: [0]*MAX_POINTS)
    num_sizes: int = 0
    type: DataType = DataType.TYPE_INT
