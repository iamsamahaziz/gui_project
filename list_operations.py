#!/usr/bin/env python3
"""
Opérations sur les listes chaînées
Traduction depuis projet_final.c
"""

from data_structures import SimpleList, DoubleList, SimpleNode, DoubleNode, DataType
from sorting_algorithms import get_compare_function
import copy


# =================================================================
# OPÉRATIONS SUR LISTES SIMPLEMENT CHAÎNÉES
# =================================================================

def simple_list_insert_end(lst: SimpleList, data: any) -> None:
    """Insère un élément à la fin de la liste"""
    new_node = SimpleNode(data=data)
    
    if not lst.head:
        lst.head = new_node
    else:
        current = lst.head
        while current.next:
            current = current.next
        current.next = new_node
    
    lst.size += 1


def simple_list_insert_at(lst: SimpleList, data: any, position: int) -> bool:
    """Insère un élément à une position donnée"""
    if position < 0 or position > lst.size:
        return False
    
    new_node = SimpleNode(data=data)
    
    if position == 0:
        new_node.next = lst.head
        lst.head = new_node
    else:
        current = lst.head
        for _ in range(position - 1):
            current = current.next
        new_node.next = current.next
        current.next = new_node
    
    lst.size += 1
    return True


def simple_list_delete_at(lst: SimpleList, position: int) -> bool:
    """Supprime un élément à une position donnée"""
    if position < 0 or position >= lst.size or not lst.head:
        return False
    
    if position == 0:
        lst.head = lst.head.next
    else:
        current = lst.head
        for _ in range(position - 1):
            current = current.next
        if current.next:
            current.next = current.next.next
    
    lst.size -= 1
    return True


def simple_list_to_string(lst: SimpleList) -> str:
    """Convertit la liste en chaîne de caractères"""
    if not lst.head:
        return "Liste vide"
    
    result = []
    current = lst.head
    while current:
        result.append(str(current.data))
        current = current.next
    
    return " → ".join(result)


def simple_list_clear(lst: SimpleList) -> None:
    """Vide la liste"""
    lst.head = None
    lst.size = 0


# =================================================================
# OPÉRATIONS SUR LISTES DOUBLEMENT CHAÎNÉES
# =================================================================

def double_list_insert_end(lst: DoubleList, data: any) -> None:
    """Insère un élément à la fin de la liste doublement chaînée"""
    new_node = DoubleNode(data=data)
    
    if not lst.head:
        lst.head = new_node
        lst.tail = new_node
    else:
        new_node.prev = lst.tail
        lst.tail.next = new_node
        lst.tail = new_node
    
    lst.size += 1


def double_list_insert_at(lst: DoubleList, data: any, position: int) -> bool:
    """Insère un élément à une position donnée"""
    if position < 0 or position > lst.size:
        return False
    
    new_node = DoubleNode(data=data)
    
    if position == 0:
        new_node.next = lst.head
        if lst.head:
            lst.head.prev = new_node
        lst.head = new_node
        if not lst.tail:
            lst.tail = new_node
    elif position == lst.size:
        double_list_insert_end(lst, data)
        return True
    else:
        current = lst.head
        for _ in range(position):
            current = current.next
        new_node.next = current
        new_node.prev = current.prev
        current.prev.next = new_node
        current.prev = new_node
    
    lst.size += 1
    return True


def double_list_delete_at(lst: DoubleList, position: int) -> bool:
    """Supprime un élément à une position donnée"""
    if position < 0 or position >= lst.size or not lst.head:
        return False
    
    if position == 0:
        lst.head = lst.head.next
        if lst.head:
            lst.head.prev = None
        else:
            lst.tail = None
    elif position == lst.size - 1:
        lst.tail = lst.tail.prev
        if lst.tail:
            lst.tail.next = None
        else:
            lst.head = None
    else:
        current = lst.head
        for _ in range(position):
            current = current.next
        current.prev.next = current.next
        current.next.prev = current.prev
    
    lst.size -= 1
    return True


def double_list_to_string(lst: DoubleList) -> str:
    """Convertit la liste doublement chaînée en chaîne"""
    if not lst.head:
        return "Liste vide"
    
    result = []
    current = lst.head
    while current:
        result.append(str(current.data))
        current = current.next
    
    return " ⇄ ".join(result)


def double_list_clear(lst: DoubleList) -> None:
    """Vide la liste doublement chaînée"""
    lst.head = None
    lst.tail = None
    lst.size = 0


# =================================================================
# TRI DES LISTES
# =================================================================

def simple_list_sort(lst: SimpleList, method: str = "insertion") -> None:
    """Trie une liste simplement chaînée"""
    if lst.size <= 1:
        return
    
    # Convertir en tableau pour trier
    data_array = []
    current = lst.head
    while current:
        data_array.append(current.data)
        current = current.next
    
    # Trier le tableau
    data_array.sort()
    
    # Remettre dans la liste
    current = lst.head
    for data in data_array:
        current.data = data
        current = current.next


def double_list_sort(lst: DoubleList, method: str = "insertion") -> None:
    """Trie une liste doublement chaînée"""
    if lst.size <= 1:
        return
    
    # Convertir en tableau pour trier
    data_array = []
    current = lst.head
    while current:
        data_array.append(current.data)
        current = current.next
    
    # Trier le tableau
    data_array.sort()
    
    # Remettre dans la liste
    current = lst.head
    for data in data_array:
        current.data = data
        current = current.next
