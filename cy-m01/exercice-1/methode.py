
"""
F1-17 - CY-M01
Projet Nairobi

Auteur : Abdoul-Hafiz DAOUDA SAIBOU
Responsabilité : Algorithme et règle d'or

Méthode : Échange par paires
"""

from string import ascii_uppercase
from types import MappingProxyType


ALPHABET = ascii_uppercase

# Les 13 paires de lettres de l'alphabet.
PAIRES = (
    "AB", "CD", "EF", "GH", "IJ",
    "KL", "MN", "OP", "QR", "ST",
    "UV", "WX", "YZ"
)


def construire_correspondance(paires):
    """Construit et valide la table de correspondance."""

    # Vérifier le nombre et la longueur des paires.
    if len(paires) != 13:
        raise ValueError("Il faut exactement 13 paires.")

    if any(len(paire) != 2 for paire in paires):
        raise ValueError(
            "Chaque paire doit contenir deux lettres."
        )

    # Vérifier que chaque lettre apparaît exactement une fois.
    if sorted("".join(paires)) != list(ALPHABET):
        raise ValueError(
            "Chaque lettre doit apparaître une seule fois."
        )

    table = {}

    for premiere, seconde in paires:

        # Correspondances pour les majuscules.
        table[premiere] = seconde
        table[seconde] = premiere

        # Correspondances pour les minuscules.
        table[premiere.lower()] = seconde.lower()
        table[seconde.lower()] = premiere.lower()

    # Vérification de la propriété d'involution.
    if any(table[table[lettre]] != lettre for lettre in table):
        raise ValueError("La méthode n'est pas réversible.")

    return table


# Table commune en lecture seule.
CORRESPONDANCE = MappingProxyType(
    construire_correspondance(PAIRES)
)
