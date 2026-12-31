from roulette import tirer


DEBUT = "<DEBUT>"
FIN = "<FIN>"


def generer(suites, longueur_max=20):
    """Genere une reponse a partir des suites de mots."""

    if longueur_max <= 0:
        raise ValueError("La longueur maximale doit etre strictement positive.")

    mot = DEBUT
    reponse = []

    while len(reponse) < longueur_max:
        mot = tirer(suites[mot])

        if mot == FIN:
            break

        reponse.append(mot)

    return reponse
