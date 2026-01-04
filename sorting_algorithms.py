#!/usr/bin/env python3
"""
Algorithmes de tri pour tableaux et listes chaînées
Conversion depuis C vers Python
"""

import time
import copy
from typing import Callable
from data_structures import (
    Array, SimpleList, DoubleList, SimpleNode, DoubleNode,
    DataType, SortMethod
)


# =================================================================
# FONCTIONS DE COMPARAISON
# =================================================================

def compare_int(a: int, b: int) -> int:
    """Compare deux entiers"""
    return a - b


def compare_float(a: float, b: float) -> int:
    """Compare deux flottants"""
    diff = a - b
    return 1 if diff > 0 else (-1 if diff < 0 else 0)


def compare_char(a: str, b: str) -> int:
    """Compare deux caractères"""
    return ord(a) - ord(b)


def compare_string(a: str, b: str) -> int:
    """Compare deux chaînes"""
    if a < b:
        return -1
    elif a > b:
        return 1
    return 0


def get_compare_function(data_type: DataType) -> Callable:
    """Retourne la fonction de comparaison appropriée"""
    if data_type == DataType.TYPE_INT:
        return compare_int
    elif data_type == DataType.TYPE_FLOAT:
        return compare_float
    elif data_type == DataType.TYPE_CHAR:
        return compare_char
    else:  # TYPE_STRING
        return compare_string


# =================================================================
# MESURE DE TEMPS EN NANOSECONDES
# =================================================================

def get_time_ns() -> int:
    """Retourne le temps actuel en nanosecondes"""
    return time.perf_counter_ns()


# =================================================================
# ALGORITHMES DE TRI POUR TABLEAUX
# =================================================================

def bubble_sort(arr: Array) -> None:
    """Tri à bulles"""
    cmp = get_compare_function(arr.type)
    n = arr.size
    
    for i in range(n - 1):
        for j in range(n - i - 1):
            if cmp(arr.data[j], arr.data[j + 1]) > 0:
                arr.data[j], arr.data[j + 1] = arr.data[j + 1], arr.data[j]


def insertion_sort(arr: Array) -> None:
    """Tri par insertion"""
    cmp = get_compare_function(arr.type)
    
    for i in range(1, arr.size):
        key = arr.data[i]
        j = i - 1
        
        while j >= 0 and cmp(arr.data[j], key) > 0:
            arr.data[j + 1] = arr.data[j]
            j -= 1
        
        arr.data[j + 1] = key


def shell_sort(arr: Array) -> None:
    """Tri de Shell"""
    cmp = get_compare_function(arr.type)
    n = arr.size
    gap = n // 2
    
    while gap > 0:
        for i in range(gap, n):
            temp = arr.data[i]
            j = i
            
            while j >= gap and cmp(arr.data[j - gap], temp) > 0:
                arr.data[j] = arr.data[j - gap]
                j -= gap
            
            arr.data[j] = temp
        gap //= 2


def quicksort_partition(arr: Array, low: int, high: int, cmp: Callable) -> int:
    """Partitionne le tableau pour QuickSort"""
    pivot = arr.data[high]
    i = low - 1
    
    for j in range(low, high):
        if cmp(arr.data[j], pivot) <= 0:
            i += 1
            arr.data[i], arr.data[j] = arr.data[j], arr.data[i]
    
    arr.data[i + 1], arr.data[high] = arr.data[high], arr.data[i + 1]
    return i + 1


def quicksort_helper(arr: Array, low: int, high: int, cmp: Callable) -> None:
    """Fonction récursive pour QuickSort"""
    if low < high:
        pi = quicksort_partition(arr, low, high, cmp)
        quicksort_helper(arr, low, pi - 1, cmp)
        quicksort_helper(arr, pi + 1, high, cmp)


def quick_sort(arr: Array) -> None:
    """Tri rapide (QuickSort)"""
    if arr.size <= 1:
        return
    
    cmp = get_compare_function(arr.type)
    quicksort_helper(arr, 0, arr.size - 1, cmp)


# =================================================================
# FONCTION PRINCIPALE DE TRI AVEC MESURE
# =================================================================

def sort_and_measure(arr: Array, method: SortMethod) -> float:
    """
    Trie le tableau et mesure le temps en nanosecondes
    Retourne le temps écoulé en nanosecondes
    """
    start = get_time_ns()
    
    if method == SortMethod.SORT_BUBBLE:
        bubble_sort(arr)
    elif method == SortMethod.SORT_INSERTION:
        insertion_sort(arr)
    elif method == SortMethod.SORT_SHELL:
        shell_sort(arr)
    elif method == SortMethod.SORT_QUICKSORT:
        quick_sort(arr)
    
    end = get_time_ns()
    return float(end - start)


# =================================================================
# ALGORITHMES DE TRI POUR LISTES SIMPLEMENT CHAÎNÉES
# =================================================================

def sort_simple_list_bubble(lst: SimpleList) -> None:
    """Tri à bulles pour liste simplement chaînée"""
    if not lst or lst.size <= 1:
        return
    
    cmp = get_compare_function(lst.type)
    
    for i in range(lst.size - 1):
        current = lst.head
        for j in range(lst.size - i - 1):
            if current and current.next and cmp(current.data, current.next.data) > 0:
                # Échanger les données
                current.data, current.next.data = current.next.data, current.data
            if current:
                current = current.next


def sort_simple_list_insertion(lst: SimpleList) -> None:
    """Tri par insertion pour liste simplement chaînée"""
    if not lst or lst.size <= 1:
        return
    
    cmp = get_compare_function(lst.type)
    sorted_head = None
    current = lst.head
    
    while current:
        next_node = current.next
        
        if not sorted_head or cmp(current.data, sorted_head.data) <= 0:
            current.next = sorted_head
            sorted_head = current
        else:
            temp = sorted_head
            while temp.next and cmp(current.data, temp.next.data) > 0:
                temp = temp.next
            current.next = temp.next
            temp.next = current
        
        current = next_node
    
    lst.head = sorted_head


def sort_simple_list_shell(lst: SimpleList) -> None:
    """Tri de Shell pour liste simplement chaînée (via tableau temporaire)"""
    if not lst or lst.size <= 1:
        return
    
    # Convertir en tableau
    temp_array = []
    current = lst.head
    while current:
        temp_array.append(current.data)
        current = current.next
    
    # Créer un Array temporaire et trier
    temp_arr = Array(data=temp_array, size=lst.size, type=lst.type)
    shell_sort(temp_arr)
    
    # Remettre dans la liste
    current = lst.head
    idx = 0
    while current:
        current.data = temp_arr.data[idx]
        current = current.next
        idx += 1


def sort_simple_list_quick(lst: SimpleList) -> None:
    """QuickSort pour liste simplement chaînée (via tableau temporaire)"""
    if not lst or lst.size <= 1:
        return
    
    # Convertir en tableau
    temp_array = []
    current = lst.head
    while current:
        temp_array.append(current.data)
        current = current.next
    
    # Créer un Array temporaire et trier
    temp_arr = Array(data=temp_array, size=lst.size, type=lst.type)
    quick_sort(temp_arr)
    
    # Remettre dans la liste
    current = lst.head
    idx = 0
    while current:
        current.data = temp_arr.data[idx]
        current = current.next
        idx += 1


# =================================================================
# ALGORITHMES DE TRI POUR LISTES DOUBLEMENT CHAÎNÉES
# =================================================================

def sort_double_list_bubble(lst: DoubleList) -> None:
    """Tri à bulles pour liste doublement chaînée"""
    if not lst or lst.size <= 1:
        return
    
    cmp = get_compare_function(lst.type)
    
    for i in range(lst.size - 1):
        current = lst.head
        for j in range(lst.size - i - 1):
            if current and current.next and cmp(current.data, current.next.data) > 0:
                current.data, current.next.data = current.next.data, current.data
            if current:
                current = current.next


def sort_double_list_insertion(lst: DoubleList) -> None:
    """Tri par insertion pour liste doublement chaînée (via tableau)"""
    if not lst or lst.size <= 1:
        return
    
    temp_array = []
    current = lst.head
    while current:
        temp_array.append(current.data)
        current = current.next
    
    temp_arr = Array(data=temp_array, size=lst.size, type=lst.type)
    insertion_sort(temp_arr)
    
    current = lst.head
    idx = 0
    while current:
        current.data = temp_arr.data[idx]
        current = current.next
        idx += 1


def sort_double_list_shell(lst: DoubleList) -> None:
    """Tri de Shell pour liste doublement chaînée (via tableau)"""
    if not lst or lst.size <= 1:
        return
    
    temp_array = []
    current = lst.head
    while current:
        temp_array.append(current.data)
        current = current.next
    
    temp_arr = Array(data=temp_array, size=lst.size, type=lst.type)
    shell_sort(temp_arr)
    
    current = lst.head
    idx = 0
    while current:
        current.data = temp_arr.data[idx]
        current = current.next
        idx += 1


def sort_double_list_quick(lst: DoubleList) -> None:
    """QuickSort pour liste doublement chaînée (via tableau)"""
    if not lst or lst.size <= 1:
        return
    
    temp_array = []
    current = lst.head
    while current:
        temp_array.append(current.data)
        current = current.next
    
    temp_arr = Array(data=temp_array, size=lst.size, type=lst.type)
    quick_sort(temp_arr)
    
    current = lst.head
    idx = 0
    while current:
        current.data = temp_arr.data[idx]
        current = current.next
        idx += 1
