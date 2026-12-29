"""Tests de la méthode d'échange par paires."""

import unittest

from methode import (
    ALPHABET,
    PAIRES,
    CORRESPONDANCE,
    construire_correspondance,
)


class MethodeTest(unittest.TestCase):

    def test_contient_les_26_lettres(self):
        self.assertEqual(len(CORRESPONDANCE.keys()), 52)
        self.assertEqual(
            set(CORRESPONDANCE.keys()),
            set(ALPHABET + ALPHABET.lower())
        )

    def test_chaque_lettre_a_une_correspondance_unique(self):
        resultat = [
            CORRESPONDANCE[lettre]
            for lettre in ALPHABET
        ]

        self.assertEqual(len(resultat), 26)
        self.assertEqual(len(set(resultat)), 26)
        self.assertEqual(set(resultat), set(ALPHABET))

    def test_chaque_paire_est_reversible(self):
        for lettre, correspondance in CORRESPONDANCE.items():
            self.assertEqual(
                CORRESPONDANCE[correspondance],
                lettre
            )

    def test_conserve_la_casse(self):
        self.assertEqual(CORRESPONDANCE["A"], "B")
        self.assertEqual(CORRESPONDANCE["a"], "b")
        self.assertEqual(CORRESPONDANCE["Z"], "Y")
        self.assertEqual(CORRESPONDANCE["z"], "y")

    def test_refuse_un_nombre_incorrect_de_paires(self):
        with self.assertRaises(ValueError):
            construire_correspondance(("AB", "CD"))

    def test_refuse_une_paire_invalide(self):
        paires = list(PAIRES)
        paires[0] = "ABC"

        with self.assertRaises(ValueError):
            construire_correspondance(tuple(paires))

    def test_refuse_les_lettres_dupliquees(self):
        paires = list(PAIRES)
        paires[0] = "AA"

        with self.assertRaises(ValueError):
            construire_correspondance(tuple(paires))


if __name__ == "__main__":
    unittest.main()
