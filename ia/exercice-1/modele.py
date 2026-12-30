import os
import re


def nettoyer(phrase):
    """Transforme une phrase en liste de mots propres."""
    phrase = phrase.lower().replace("’", "'")
    phrase = re.sub(r"[^\w\s']", " ", phrase)
    return phrase.split()


class Modele:
    def __init__(self):
        self.suites = {}

    def apprendre(self, phrase):
        mots = nettoyer(phrase)
        for mot, suite in zip(mots, mots[1:]):
            compteurs = self.suites.setdefault(mot, {})
            compteurs[suite] = compteurs.get(suite, 0) + 1

    def frequences(self, mot):
        compteurs = self.suites.get(mot.lower().strip(), {})
        total = sum(compteurs.values())
        if total == 0:
            return {}
        return {suite: n / total for suite, n in compteurs.items()}

    def propositions(self, mot, nombre=3):
        compteurs = self.suites.get(mot.lower().strip(), {})
        total = sum(compteurs.values())
        classement = sorted(compteurs.items(), key=lambda x: (-x[1], x[0]))
        return [(suite, n / total) for suite, n in classement[:nombre]]


def charger_corpus(modele, dossier):
    nb = 0
    for nom in sorted(os.listdir(dossier)):
        if nom.endswith(".txt"):
            with open(os.path.join(dossier, nom), encoding="utf-8") as f:
                for ligne in f:
                    if ligne.strip():
                        modele.apprendre(ligne)
                        nb += 1
    return nb
