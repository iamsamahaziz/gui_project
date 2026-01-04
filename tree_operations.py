#!/usr/bin/env python3
"""
Opérations sur les arbres
Traduction depuis projet_final.c
Arbres binaires, AVL, et N-aires
"""

from data_structures import Tree, BinaryTreeNode, NaryTreeNode, TreeType, DataType, TraversalType
from typing import List, Optional, Any
import copy


# =================================================================
# OPÉRATIONS SUR ARBRES BINAIRES
# =================================================================

def binary_tree_insert(tree: Tree, data: any) -> bool:
    """Insère un élément dans un arbre binaire"""
    def insert_recursive(node: Optional[BinaryTreeNode], value: any) -> BinaryTreeNode:
        if node is None:
            return BinaryTreeNode(data=value, height=1, balance=0)
        
        if value < node.data:
            node.left = insert_recursive(node.left, value)
        elif value > node.data:
            node.right = insert_recursive(node.right, value)
        else:
            return node  # Valeur déjà présente
        
        # Mettre à jour la hauteur
        left_height = node.left.height if node.left else 0
        right_height = node.right.height if node.right else 0
        node.height = 1 + max(left_height, right_height)
        node.balance = right_height - left_height
        
        return node
    
    tree.binary_root = insert_recursive(tree.binary_root, data)
    tree.size += 1
    tree.depth = tree.binary_root.height if tree.binary_root else 0
    return True


def binary_tree_search(tree: Tree, data: any) -> bool:
    """Recherche un élément dans l'arbre"""
    def search_recursive(node: Optional[BinaryTreeNode], value: any) -> bool:
        if node is None:
            return False
        if value == node.data:
            return True
        elif value < node.data:
            return search_recursive(node.left, value)
        else:
            return search_recursive(node.right, value)
    
    return search_recursive(tree.binary_root, data)


def binary_tree_delete(tree: Tree, data: any) -> bool:
    """Supprime un élément de l'arbre"""
    def find_min(node: BinaryTreeNode) -> BinaryTreeNode:
        while node.left:
            node = node.left
        return node
    
    def delete_recursive(node: Optional[BinaryTreeNode], value: any) -> Optional[BinaryTreeNode]:
        if node is None:
            return None
        
        if value < node.data:
            node.left = delete_recursive(node.left, value)
        elif value > node.data:
            node.right = delete_recursive(node.right, value)
        else:
            # Nœud trouvé
            if node.left is None:
                return node.right
            elif node.right is None:
                return node.left
            
            # Nœud avec deux enfants
            min_node = find_min(node.right)
            node.data = min_node.data
            node.right = delete_recursive(node.right, min_node.data)
        
        # Mettre à jour hauteur
        if node:
            left_height = node.left.height if node.left else 0
            right_height = node.right.height if node.right else 0
            node.height = 1 + max(left_height, right_height)
            node.balance = right_height - left_height
        
        return node
    
    if binary_tree_search(tree, data):
        tree.binary_root = delete_recursive(tree.binary_root, data)
        tree.size -= 1
        tree.depth = tree.binary_root.height if tree.binary_root else 0
        return True
    return False


# =================================================================
# PARCOURS D'ARBRES
# =================================================================

def tree_traverse_preorder(node: Optional[BinaryTreeNode], result: List) -> None:
    """Parcours préordre"""
    if node:
        result.append(node.data)
        tree_traverse_preorder(node.left, result)
        tree_traverse_preorder(node.right, result)


def tree_traverse_inorder(node: Optional[BinaryTreeNode], result: List) -> None:
    """Parcours inordre"""
    if node:
        tree_traverse_inorder(node.left, result)
        result.append(node.data)
        tree_traverse_inorder(node.right, result)


def tree_traverse_postorder(node: Optional[BinaryTreeNode], result: List) -> None:
    """Parcours postordre"""
    if node:
        tree_traverse_postorder(node.left, result)
        tree_traverse_postorder(node.right, result)
        result.append(node.data)


def tree_traverse_levelorder(node: Optional[BinaryTreeNode], result: List) -> None:
    """Parcours par niveau"""
    if not node:
        return
    
    queue = [node]
    while queue:
        current = queue.pop(0)
        result.append(current.data)
        if current.left:
            queue.append(current.left)
        if current.right:
            queue.append(current.right)


def tree_traverse(tree: Tree, traversal_type: TraversalType) -> List:
    """Parcourt l'arbre selon le type spécifié"""
    result = []
    
    if tree.type in [TreeType.TREE_BINARY, TreeType.TREE_AVL]:
        if traversal_type == TraversalType.TRAVERSAL_PREORDER:
            tree_traverse_preorder(tree.binary_root, result)
        elif traversal_type == TraversalType.TRAVERSAL_INORDER:
            tree_traverse_inorder(tree.binary_root, result)
        elif traversal_type == TraversalType.TRAVERSAL_POSTORDER:
            tree_traverse_postorder(tree.binary_root, result)
        elif traversal_type == TraversalType.TRAVERSAL_LEVELORDER:
            tree_traverse_levelorder(tree.binary_root, result)
    
    return result


# =================================================================
# ARBRES N-AIRES
# =================================================================

def nary_tree_insert(tree: Tree, data: any) -> bool:
    """Insère un élément dans un arbre N-aire"""
    new_node = NaryTreeNode(data=data, max_children=tree.nary_degree)
    new_node.children = []
    new_node.child_count = 0
    
    if tree.nary_root is None:
        tree.nary_root = new_node
        tree.size = 1
        tree.depth = 1
        return True
    
    # Insertion en largeur (trouve le premier nœud avec de la place)
    queue = [tree.nary_root]
    while queue:
        current = queue.pop(0)
        if current.child_count < current.max_children:
            current.children.append(new_node)
            current.child_count += 1
            tree.size += 1
            # Recalculer la profondeur
            tree.depth = nary_tree_height(tree.nary_root)
            return True
        for child in current.children:
            queue.append(child)
    
    return False


def nary_tree_height(node: Optional[NaryTreeNode]) -> int:
    """Calcule la hauteur d'un arbre N-aire"""
    if not node:
        return 0
    
    max_height = 0
    for child in node.children:
        child_height = nary_tree_height(child)
        max_height = max(max_height, child_height)
    
    return 1 + max_height


def nary_tree_to_string(node: Optional[NaryTreeNode], level: int = 0) -> str:
    """Convertit un arbre N-aire en chaîne"""
    if not node:
        return "Arbre vide"
    
    result = "  " * level + f"└─ {node.data}\n"
    for child in node.children:
        result += nary_tree_to_string(child, level + 1)
    
    return result


# =================================================================
# UTILITAIRES
# =================================================================

def tree_clear(tree: Tree) -> None:
    """Vide l'arbre"""
    tree.binary_root = None
    tree.nary_root = None
    tree.size = 0
    tree.depth = 0


def tree_to_string(tree: Tree) -> str:
    """Convertit l'arbre en chaîne de caractères"""
    if tree.size == 0:
        return "Arbre vide"
    
    if tree.type in [TreeType.TREE_BINARY, TreeType.TREE_AVL]:
        result = tree_traverse(tree, TraversalType.TRAVERSAL_INORDER)
        return " → ".join(map(str, result))
    elif tree.type == TreeType.TREE_NARY:
        return nary_tree_to_string(tree.nary_root)
    
    return "Type d'arbre inconnu"
