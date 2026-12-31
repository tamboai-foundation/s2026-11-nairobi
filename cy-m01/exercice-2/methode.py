
"""
F1-18 / CY-M01
Responsable : Abdoul-Hafiz DAOUDA SAIBOU
Génération de l'alphabet de substitution.
"""

from string import ascii_uppercase, ascii_letters

ALPHABET = ascii_uppercase


def supprimer_repetitions(mot_cle: str) -> str:
    """Valide le mot-clé et supprime les répétitions."""

    if not isinstance(mot_cle, str):
        raise TypeError(
            "Le mot-clé doit être une chaîne de caractères."
        )

    if not mot_cle:
        raise ValueError("Le mot-clé ne doit pas être vide.")

    if any(lettre not in ascii_letters for lettre in mot_cle):
        raise ValueError(
            "Le mot-clé doit contenir uniquement des lettres A-Z."
        )

    lettres_uniques = []
    lettres_vues = set()

    for lettre in mot_cle.upper():

        if lettre not in lettres_vues:
            lettres_uniques.append(lettre)
            lettres_vues.add(lettre)

    return "".join(lettres_uniques)


def generer_alphabet(mot_cle: str) -> str:
    """Construit l'alphabet de substitution."""

    prefixe = supprimer_repetitions(mot_cle)
    lettres_vues = set(prefixe)

    lettres_restantes = "".join(
        lettre for lettre in ALPHABET
        if lettre not in lettres_vues
    )

    return prefixe + lettres_restantes


if __name__ == "__main__":

    mot_cle = "NAIROBI"

    print("Mot-clé original :", mot_cle)
    print("Sans répétition :", supprimer_repetitions(mot_cle))
    print("Alphabet original :", ALPHABET)
    print("Alphabet protégé :", generer_alphabet(mot_cle))
