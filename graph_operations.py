#!/usr/bin/env python3
"""
Opérations sur les graphes
Traduction depuis projet_final.c
Dijkstra, Bellman-Ford, Floyd-Warshall
"""

from data_structures import Graph, GraphOrientation, INFINITY_DIST, MAX_VERTICES
from typing import List, Tuple, Optional


# =================================================================
# CRÉATION ET MANIPULATION DE GRAPHES
# =================================================================

def graph_create(vertices: int, orientation: GraphOrientation) -> Graph:
    """Crée un nouveau graphe"""
    graph = Graph()
    graph.vertices = vertices
    graph.edges = 0
    graph.orientation = orientation
    
    # Initialiser la matrice d'adjacence
    for i in range(MAX_VERTICES):
        for j in range(MAX_VERTICES):
            graph.adjacency_matrix[i][j] = 0
    
    return graph


def graph_add_edge(graph: Graph, source: int, dest: int, weight: int) -> bool:
    """Ajoute une arête au graphe"""
    if source < 0 or source >= graph.vertices or dest < 0 or dest >= graph.vertices:
        return False
    
    graph.adjacency_matrix[source][dest] = weight
    
    if graph.orientation == GraphOrientation.GRAPH_UNDIRECTED:
        graph.adjacency_matrix[dest][source] = weight
    
    graph.edges += 1
    return True


def graph_remove_edge(graph: Graph, source: int, dest: int) -> bool:
    """Supprime une arête du graphe"""
    if source < 0 or source >= graph.vertices or dest < 0 or dest >= graph.vertices:
        return False
    
    graph.adjacency_matrix[source][dest] = 0
    
    if graph.orientation == GraphOrientation.GRAPH_UNDIRECTED:
        graph.adjacency_matrix[dest][source] = 0
    
    graph.edges -= 1
    return True


# =================================================================
# ALGORITHME DE DIJKSTRA
# =================================================================

def dijkstra(graph: Graph, source: int) -> Tuple[List[int], List[int]]:
    """
    Algorithme de Dijkstra pour le plus court chemin
    Retourne (distances, predecesseurs)
    """
    if source < 0 or source >= graph.vertices:
        return None, None
    
    distances = [INFINITY_DIST] * graph.vertices
    predecessors = [-1] * graph.vertices
    visited = [False] * graph.vertices
    
    distances[source] = 0
    
    for _ in range(graph.vertices):
        # Trouver le sommet non visité avec la plus petite distance
        min_dist = INFINITY_DIST
        min_vertex = -1
        
        for v in range(graph.vertices):
            if not visited[v] and distances[v] < min_dist:
                min_dist = distances[v]
                min_vertex = v
        
        if min_vertex == -1:
            break
        
        visited[min_vertex] = True
        
        # Mettre à jour les distances des voisins
        for v in range(graph.vertices):
            weight = graph.adjacency_matrix[min_vertex][v]
            if weight > 0 and weight < INFINITY_DIST and not visited[v]:
                new_dist = distances[min_vertex] + weight
                if new_dist < distances[v]:
                    distances[v] = new_dist
                    predecessors[v] = min_vertex
    
    return distances, predecessors


# =================================================================
# ALGORITHME DE BELLMAN-FORD
# =================================================================

def bellman_ford(graph: Graph, source: int) -> Tuple[List[int], List[int], bool]:
    """
    Algorithme de Bellman-Ford (gère les poids négatifs)
    Retourne (distances, predecesseurs, success)
    success = False si cycle négatif détecté
    """
    if source < 0 or source >= graph.vertices:
        return None, None, False
    
    distances = [INFINITY_DIST] * graph.vertices
    predecessors = [-1] * graph.vertices
    
    distances[source] = 0
    
    # Relaxation des arêtes (V-1 fois)
    for _ in range(graph.vertices - 1):
        for u in range(graph.vertices):
            for v in range(graph.vertices):
                weight = graph.adjacency_matrix[u][v]
                if weight > 0 and weight < INFINITY_DIST:
                    if distances[u] != INFINITY_DIST and distances[u] + weight < distances[v]:
                        distances[v] = distances[u] + weight
                        predecessors[v] = u
    
    # Détection de cycle négatif
    for u in range(graph.vertices):
        for v in range(graph.vertices):
            weight = graph.adjacency_matrix[u][v]
            if weight > 0 and weight < INFINITY_DIST:
                if distances[u] != INFINITY_DIST and distances[u] + weight < distances[v]:
                    return distances, predecessors, False  # Cycle négatif détecté
    
    return distances, predecessors, True


# =================================================================
# ALGORITHME DE FLOYD-WARSHALL
# =================================================================

def floyd_warshall(graph: Graph) -> Tuple[List[List[int]], List[List[int]]]:
    """
    Algorithme de Floyd-Warshall (tous les plus courts chemins)
    Retourne (distances, next_matrix)
    """
    distances = [[INFINITY_DIST] * graph.vertices for _ in range(graph.vertices)]
    next_matrix = [[-1] * graph.vertices for _ in range(graph.vertices)]
    
    # Initialisation
    for i in range(graph.vertices):
        for j in range(graph.vertices):
            if i == j:
                distances[i][j] = 0
                next_matrix[i][j] = i
            elif graph.adjacency_matrix[i][j] > 0 and graph.adjacency_matrix[i][j] < INFINITY_DIST:
                distances[i][j] = graph.adjacency_matrix[i][j]
                next_matrix[i][j] = j
    
    # Algorithme principal
    for k in range(graph.vertices):
        for i in range(graph.vertices):
            for j in range(graph.vertices):
                if distances[i][k] != INFINITY_DIST and distances[k][j] != INFINITY_DIST:
                    if distances[i][k] + distances[k][j] < distances[i][j]:
                        distances[i][j] = distances[i][k] + distances[k][j]
                        next_matrix[i][j] = next_matrix[i][k]
    
    return distances, next_matrix


# =================================================================
# UTILITAIRES
# =================================================================

def get_path(predecessors: List[int], source: int, dest: int) -> List[int]:
    """Reconstruit le chemin depuis la source vers la destination"""
    if predecessors[dest] == -1:
        return []
    
    path = []
    current = dest
    
    while current != source:
        path.append(current)
        current = predecessors[current]
        if current == -1:
            return []
    
    path.append(source)
    path.reverse()
    
    return path


def graph_to_string(graph: Graph) -> str:
    """Convertit le graphe en chaîne de caractères"""
    result = f"Graphe: {graph.vertices} sommets, {graph.edges} arêtes\n"
    result += f"Type: {'Orienté' if graph.orientation == GraphOrientation.GRAPH_DIRECTED else 'Non orienté'}\n\n"
    result += "Matrice d'adjacence:\n"
    
    for i in range(graph.vertices):
        row = []
        for j in range(graph.vertices):
            val = graph.adjacency_matrix[i][j]
            if val == 0:
                row.append("  0")
            elif val >= INFINITY_DIST:
                row.append("  ∞")
            else:
                row.append(f"{val:3d}")
        result += " ".join(row) + "\n"
    
    return result
