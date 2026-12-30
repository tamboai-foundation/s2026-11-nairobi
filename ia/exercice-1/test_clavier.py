
"""Tests du modèle de prédiction de mots."""

import unittest
from pathlib import Path

from modele import Modele, charger_corpus


DOSSIER_CORPUS = Path(__file__).resolve().parent / "corpus"


class TestClavier(unittest.TestCase):

    # TEST 1 : les fréquences doivent faire 100 %.
    def test_frequences_font_100_pourcent(self):

        modele = Modele()

        modele.apprendre("je mange")
        modele.apprendre("je mange")
        modele.apprendre("je dors")

        frequences = modele.frequences("je")

        self.assertAlmostEqual(sum(frequences.values()), 1.0)
        self.assertAlmostEqual(frequences["mange"], 2 / 3)
        self.assertAlmostEqual(frequences["dors"], 1 / 3)

    # TEST 2 : un mot inconnu retourne [].
    def test_mot_inconnu(self):

        modele = Modele()
        modele.apprendre("je mange")

        self.assertEqual(modele.propositions("inconnu"), [])

    # TEST 3 : un nouveau message change les propositions.
    def test_nouveau_message_change_propositions(self):

        modele = Modele()

        modele.apprendre("je mange")
        avant = modele.propositions("je")

        modele.apprendre("je dors")
        apres = modele.propositions("je")

        self.assertNotEqual(avant, apres)
        self.assertIn(("dors", 0.5), apres)

    # TEST 4 : le corpus contient au moins 200 phrases.
    def test_corpus_contient_au_moins_200_phrases(self):

        self.assertTrue(
            DOSSIER_CORPUS.is_dir(),
            f"Dossier du corpus introuvable : {DOSSIER_CORPUS}"
        )

        modele = Modele()

        nb_phrases = charger_corpus(modele, DOSSIER_CORPUS)

        self.assertGreaterEqual(nb_phrases, 200)


if __name__ == "__main__":
    unittest.main()
