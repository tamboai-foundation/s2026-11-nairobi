import os
import re

from roulette import tirer


DEBUT = "<DEBUT>"
FIN = "<FIN>"


def nettoyer(phrase):
    """Transforme une phrase en liste de mots propres."""

    phrase = phrase.lower().replace("’", "'")
    phrase = re.sub(r"[^\w\s']", " ", phrase)
    return phrase.split()


class Generateur:
    """Apprend des suites de mots et genere des reponses."""

    def __init__(self):
        self.suites = {}

    def apprendre(self, phrase):
        mots = nettoyer(phrase)

        if not mots:
            return

        ajouter_suite(self.suites, DEBUT, mots[0])

        for mot, suite in zip(mots, mots[1:]):
            ajouter_suite(self.suites, mot, suite)

        ajouter_suite(self.suites, mots[-1], FIN)

    def generer(self, longueur_max=20):
        return generer(self.suites, longueur_max)


def ajouter_suite(suites, mot, suite):
    compteurs = suites.setdefault(mot, {})
    compteurs[suite] = compteurs.get(suite, 0) + 1


def generer(suites, longueur_max=20):
    """Genere une reponse a partir des suites de mots."""

    if longueur_max <= 0:
        raise ValueError("La longueur maximale doit etre strictement positive.")

    mot = DEBUT
    reponse = []

    while len(reponse) < longueur_max:
        mot = tirer(suites.get(mot, {}))

        if mot == FIN:
            break

        reponse.append(mot)

    return reponse


def charger_corpus(generateur, dossier):
    """Apprend chaque ligne non vide des fichiers texte du dossier."""

    nombre_lignes = 0

    for nom in sorted(os.listdir(dossier)):
        if not nom.endswith(".txt"):
            continue

        chemin = os.path.join(dossier, nom)
        with open(chemin, encoding="utf-8") as fichier:
            for ligne in fichier:
                if ligne.strip():
                    generateur.apprendre(ligne)
                    nombre_lignes += 1

    return nombre_lignes
