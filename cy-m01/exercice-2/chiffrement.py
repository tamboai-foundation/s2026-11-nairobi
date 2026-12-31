
from methode import ALPHABET, generer_alphabet


def chiffrer(texte, mot_cle):
    """
    Chiffre un texte à l'aide d'un alphabet de substitution.

    Les majuscules, minuscules, espaces et caractères
    spéciaux sont conservés correctement.
    """

    alphabet_substitue = generer_alphabet(mot_cle)

    # Correspondance des lettres majuscules
    table_maj = str.maketrans(ALPHABET, alphabet_substitue)

    # Correspondance des lettres minuscules
    table_min = str.maketrans(
        ALPHABET.lower(),
        alphabet_substitue.lower()
    )

    texte_chiffre = texte.translate(table_maj)
    texte_chiffre = texte_chiffre.translate(table_min)

    return texte_chiffre


def dechiffrer(texte, mot_cle):
    """
    Déchiffre un texte à l'aide de l'alphabet de substitution.

    Permet de retrouver le texte original.
    """

    alphabet_substitue = generer_alphabet(mot_cle)

    # Correspondance inverse des lettres majuscules
    table_maj = str.maketrans(alphabet_substitue, ALPHABET)

    # Correspondance inverse des lettres minuscules
    table_min = str.maketrans(
        alphabet_substitue.lower(),
        ALPHABET.lower()
    )

    texte_dechiffre = texte.translate(table_maj)
    texte_dechiffre = texte_dechiffre.translate(table_min)

    return texte_dechiffre
