import random


def tirer(poids):
    """Choisit un mot aléatoirement selon son poids."""

    if not poids:
        raise ValueError("Le dictionnaire des poids est vide.")

    if any(valeur < 0 for valeur in poids.values()):
        raise ValueError("Les poids ne peuvent pas être négatifs.")

    total = sum(poids.values())

    if total <= 0:
        raise ValueError("Le total des poids doit être strictement positif.")

    nombre = random.random() * total

    cumul = 0

    for mot, valeur in poids.items():
        cumul += valeur

        if nombre < cumul:
            return mot
