"""Protection bijective de texte avec une clé."""

from string import ascii_lowercase, ascii_uppercase


__all__ = ["proteger"]


def _normaliser_cle(cle):
    """Convertit une clé entière ou textuelle en décalages de 0 à 25."""

    if isinstance(cle, bool):
        raise TypeError("La clé doit être un entier ou une chaîne.")

    if isinstance(cle, int):
        return cle % len(ascii_uppercase)

    if isinstance(cle, str):
        if not cle:
            raise ValueError("La clé ne peut pas être vide.")
        alphabet = ascii_uppercase + ascii_lowercase
        if any(caractere not in alphabet for caractere in cle):
            raise ValueError(
                "Une clé textuelle ne peut contenir que des lettres ASCII."
            )
        return tuple(
            ord(caractere.upper()) - ord("A") for caractere in cle
        )

    raise TypeError("La clé doit être un entier ou une chaîne.")


def proteger(texte, cle):
    """Protège *texte* avec un décalage César dérivé de *cle*.

    Les majuscules restent majuscules et les minuscules restent minuscules.
    Les espaces, chiffres, ponctuation, accents et autres caractères sont
    conservés tels quels. Une clé entière représente un décalage constant;
    une chaîne représente une clé Vigenère composée de lettres ASCII.

    Chaque lettre ASCII est déplacée dans son propre alphabet. Cette
    transformation est donc bijective: deux lettres différentes ne peuvent
    jamais produire la même lettre protégée.
    """

    if not isinstance(texte, str):
        raise TypeError("Le texte doit être une chaîne.")

    decalages = _normaliser_cle(cle)
    resultat = []
    position_cle = 0

    for caractere in texte:
        if caractere in ascii_uppercase:
            decalage = (
                decalages
                if isinstance(decalages, int)
                else decalages[position_cle % len(decalages)]
            )
            indice = (ord(caractere) - ord("A") + decalage) % 26
            resultat.append(ascii_uppercase[indice])
        elif caractere in ascii_lowercase:
            decalage = (
                decalages
                if isinstance(decalages, int)
                else decalages[position_cle % len(decalages)]
            )
            indice = (ord(caractere) - ord("a") + decalage) % 26
            resultat.append(ascii_lowercase[indice])
        else:
            resultat.append(caractere)
            continue

        position_cle += 1

    return "".join(resultat)
