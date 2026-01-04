"""
Utilitaires pour l'application d'analyse de tri
Contient les enums, fonctions de comparaison, génération de données et mesure de temps
"""

from enum import Enum
import time
import random
import string


class DataType(Enum):
    """Types de données supportés"""
    INT = 0
    FLOAT = 1
    CHAR = 2
    STRING = 3


class SortMethod(Enum):
    """Méthodes de tri disponibles"""
    BUBBLE = 0
    INSERTION = 1
    SHELL = 2
    QUICKSORT = 3


class StructureType(Enum):
    """Types de structures de données"""
    ARRAY = 0
    SIMPLE_LIST = 1
    DOUBLE_LIST = 2


class TreeType(Enum):
    """Types d'arbres"""
    BINARY = 0
    AVL = 1
    NARY = 2


class TraversalType(Enum):
    """Types de parcours d'arbre"""
    PREORDER = 0
    INORDER = 1
    POSTORDER = 2
    LEVELORDER = 3


# Constantes
MAX_SIZE_FAST = 1000000
MAX_SIZE_SLOW = 10000
MAX_STR_LEN = 50


def get_compare_function(data_type):
    """Retourne la fonction de comparaison appropriée selon le type de données"""
    if data_type == DataType.INT:
        return lambda a, b: a - b
    elif data_type == DataType.FLOAT:
        diff = a - b
        return 1 if diff > 0 else (-1 if diff < 0 else 0)
    elif data_type == DataType.CHAR:
        return lambda a, b: ord(a) - ord(b)
    elif data_type == DataType.STRING:
        return lambda a, b: -1 if a < b else (1 if a > b else 0)
    else:
        return lambda a, b: 0


def compare_int(a, b):
    """Compare deux entiers"""
    return a - b


def compare_float(a, b):
    """Compare deux flottants"""
    diff = a - b
    return 1 if diff > 0 else (-1 if diff < 0 else 0)


def compare_char(a, b):
    """Compare deux caractères"""
    return ord(a) - ord(b)


def compare_string(a, b):
    """Compare deux chaînes"""
    return -1 if a < b else (1 if a > b else 0)


def format_time_ns(nanoseconds):
    """
    Formate le temps en nanosecondes de façon lisible
    
    Args:
        nanoseconds: Temps en nanosecondes
        
    Returns:
        Chaîne formatée (ex: "1.5 ms", "250 µs", "50 ns")
    """
    if nanoseconds >= 1_000_000_000:
        return f"{nanoseconds / 1_000_000_000:.3f} s"
    elif nanoseconds >= 1_000_000:
        return f"{nanoseconds / 1_000_000:.3f} ms"
    elif nanoseconds >= 1_000:
        return f"{nanoseconds / 1_000:.3f} µs"
    else:
        return f"{nanoseconds:.0f} ns"


def generate_random_data(data_type, size):
    """
    Génère des données aléatoires selon le type
    
    Args:
        data_type: Type de données (DataType enum)
        size: Nombre d'éléments à générer
        
    Returns:
        Liste de données aléatoires
    """
    if data_type == DataType.INT:
        return [random.randint(0, 9999) for _ in range(size)]
    elif data_type == DataType.FLOAT:
        return [random.uniform(0, 100) for _ in range(size)]
    elif data_type == DataType.CHAR:
        return [random.choice(string.ascii_uppercase) for _ in range(size)]
    elif data_type == DataType.STRING:
        result = []
        for _ in range(size):
            length = random.randint(3, 10)
            s = ''.join(random.choices(string.ascii_lowercase, k=length))
            result.append(s)
        return result
    return []


def parse_manual_input(text, data_type):
    """
    Parse l'entrée manuelle de l'utilisateur
    
    Args:
        text: Texte saisi par l'utilisateur
        data_type: Type de données attendu
        
    Returns:
        Liste de valeurs parsées
    """
    if not text.strip():
        return []
    
    tokens = [t.strip() for t in text.replace(',', ' ').split() if t.strip()]
    result = []
    
    for token in tokens:
        try:
            if data_type == DataType.INT:
                result.append(int(token))
            elif data_type == DataType.FLOAT:
                result.append(float(token))
            elif data_type == DataType.CHAR:
                result.append(token[0] if token else ' ')
            elif data_type == DataType.STRING:
                result.append(token[:MAX_STR_LEN])
        except (ValueError, IndexError):
            continue
    
    return result


def measure_sort_time(sort_func, arr, compare_func):
    """
    Mesure le temps d'exécution d'un tri en nanosecondes
    
    Args:
        sort_func: Fonction de tri à mesurer
        arr: Tableau à trier (sera modifié)
        compare_func: Fonction de comparaison
        
    Returns:
        Temps en nanosecondes
    """
    start = time.perf_counter_ns()
    sort_func(arr, compare_func)
    end = time.perf_counter_ns()
    return end - start


def array_to_string_vertical(arr, data_type, max_display=500):
    """
    Convertit un tableau en chaîne avec affichage vertical
    
    Args:
        arr: Tableau à afficher
        data_type: Type de données
        max_display: Nombre maximum d'éléments à afficher
        
    Returns:
        Chaîne formatée
    """
    if not arr:
        return "Tableau vide\n"
    
    result = []
    display_count = min(len(arr), max_display)
    
    for i in range(display_count):
        if data_type == DataType.INT:
            result.append(f"[{arr[i]}]")
        elif data_type == DataType.FLOAT:
            result.append(f"[{arr[i]:.2f}]")
        elif data_type == DataType.CHAR:
            result.append(f"[{arr[i]}]")
        elif data_type == DataType.STRING:
            result.append(f'["{arr[i]}"]')
    
    output = '\n'.join(result)
    
    if len(arr) > max_display:
        output += f"\n\n... [{len(arr)} éléments au total] ..."
    
    return output + '\n'
