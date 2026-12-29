"""Déprotection bijective de texte par échange de paires."""

from methode import CORRESPONDANCE

__all__ = ["deproteger"]


def deproteger(texte):
    """Déprotège un texte en échangeant les lettres par paires.

    Les caractères qui ne sont pas des lettres ASCII
    sont conservés tels quels.
    """

    if not isinstance(texte, str):
        raise TypeError("Le texte doit être une chaîne.")

    resultat = []

    for caractere in texte:
        resultat.append(CORRESPONDANCE.get(caractere, caractere))

    return "".join(resultat)
