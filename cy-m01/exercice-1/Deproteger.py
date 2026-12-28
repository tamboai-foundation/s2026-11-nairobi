"""Déprotection bijective de texte avec une clé."""

from string import ascii_lowercase, ascii_uppercase

from Proteger import _normaliser_cle


__all__ = ["deproteger"]


def deproteger(texte, cle):
    """Déprotège un texte avec une clé entière ou textuelle.

    Une clé entière inverse un décalage César.
    Une clé textuelle inverse un chiffrement Vigenère.

    Les majuscules et minuscules conservent leur casse.
    Les caractères hors alphabet ASCII sont conservés
    et ne consomment pas la clé.
    """

    if not isinstance(texte, str):
        raise TypeError("Le texte doit être une chaîne.")

    decalages = _normaliser_cle(cle)

    if texte == "":
        return ""

    resultat = []
    position_cle = 0

    for caractere in texte:

        if caractere in ascii_uppercase:
            decalage = (
                decalages
                if isinstance(decalages, int)
                else decalages[position_cle % len(decalages)]
            )

            indice = (ord(caractere) - ord("A") - decalage) % 26
            resultat.append(ascii_uppercase[indice])

        elif caractere in ascii_lowercase:
            decalage = (
                decalages
                if isinstance(decalages, int)
                else decalages[position_cle % len(decalages)]
            )

            indice = (ord(caractere) - ord("a") - decalage) % 26
            resultat.append(ascii_lowercase[indice])

        else:
            resultat.append(caractere)
            continue

        position_cle += 1

    return "".join(resultat)
