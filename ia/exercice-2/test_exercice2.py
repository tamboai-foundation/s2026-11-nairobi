"""F1-23 : six tests automatisés du générateur et du tirage pondéré."""

import random
import unittest
from collections import Counter
from pathlib import Path

from roulette import tirer


DOSSIER_CORPUS = Path(__file__).resolve().parent / "corpus"


class TestAvecHasard(unittest.TestCase):
    def setUp(self):
        # Reproductibilité, sans modifier durablement l'état du hasard.
        self.addCleanup(random.setstate, random.getstate())
        random.seed(12345)


class TestRoulette(TestAvecHasard):
    def test_proportions_tirage_pondere(self):
        poids = {"bien": 5, "fatigué": 3, "occupé": 2}
        n = 10_000
        compteurs = Counter(tirer(poids) for _ in range(n))

        self.assertEqual(set(compteurs), set(poids))

        for mot, poids_mot in poids.items():
            with self.subTest(mot=mot):
                self.assertAlmostEqual(
                    compteurs[mot] / n,
                    poids_mot / sum(poids.values()),
                    delta=0.03,
                )

    def test_poids_zero_jamais_tire(self):
        poids = {"jamais": 0, "bien": 5, "calme": 3}

        for _ in range(1_000):
            self.assertIn(tirer(poids), {"bien", "calme"})

    def test_dictionnaire_vide(self):
        with self.assertRaises(ValueError) as erreur:
            tirer({})

        self.assertTrue(str(erreur.exception).strip())


class TestGenerateur(TestAvecHasard):
    def creer_generateur(self):
        # Import local : les tests de roulette restent exécutables
        # même lorsque la classe Generateur n'est pas encore disponible.
        from generateur import Generateur

        generateur = Generateur()

        for phrase in (
            "je vais bien",
            "je suis fatigué",
            "tout va bien",
            "tout est calme",
        ):
            generateur.apprendre(phrase)

        return generateur

    def mots_reponse(self, reponse):
        # Accepter le format liste actuel ou une phrase sous forme de str.
        if isinstance(reponse, str):
            return reponse.split()

        self.assertIsInstance(reponse, list)
        self.assertTrue(all(isinstance(mot, str) for mot in reponse))
        return reponse

    def test_reponses_varient(self):
        generateur = self.creer_generateur()

        reponses = {
            tuple(self.mots_reponse(generateur.generer()))
            for _ in range(20)
        }

        self.assertGreaterEqual(len(reponses), 2)

    def test_paires_jamais_vues(self):
        generateur = self.creer_generateur()

        for i in range(500):
            mots = ["<DEBUT>"] + self.mots_reponse(
                generateur.generer()
            ) + ["<FIN>"]

            for premier, second in zip(mots, mots[1:]):
                with self.subTest(reponse=i, paire=(premier, second)):
                    self.assertIn(premier, generateur.suites)
                    self.assertIn(second, generateur.suites[premier])

    def test_corpus_au_moins_200_reponses(self):
        from generateur import Generateur, charger_corpus

        self.assertTrue(
            DOSSIER_CORPUS.is_dir(),
            f"Dossier corpus introuvable : {DOSSIER_CORPUS}",
        )

        generateur = Generateur()
        nb = charger_corpus(generateur, str(DOSSIER_CORPUS))

        self.assertGreaterEqual(
            nb, 200, f"Corpus insuffisant : {nb} réponses chargées."
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
