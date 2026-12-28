"""Tests de la protection bijective."""

import unittest

from Proteger import proteger


class ProtegerTest(unittest.TestCase):

    def test_decale_majuscules_et_minuscules_en_conservant_la_casse(self):
        self.assertEqual(proteger("AbZz", 1), "BcAa")

    def test_conserve_les_caracteres_hors_alphabet(self):
        texte = "Bonjour 123 ! éà ç €\n"
        self.assertEqual(proteger(texte, 0), texte)

    def test_une_cle_textuelle_est_deterministe(self):
        self.assertEqual(proteger("ABC", "CLE"), "CMG")
        self.assertEqual(proteger("A", "B"), "B")

    def test_les_caracteres_hors_alphabet_ne_consomme_pas_la_cle(self):
        self.assertEqual(proteger("A é B", "BC"), "B é D")

    def test_une_cle_entiere_negative_est_acceptee(self):
        self.assertEqual(proteger("A", -1), "Z")

    def test_toutes_les_lettres_protegees_sont_distinctes(self):
        alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        protege = proteger(alphabet, 7)
        self.assertEqual(len(set(protege)), 26)
        self.assertEqual(set(protege), set(alphabet))

    def test_une_cle_vide_est_refusee(self):
        with self.assertRaises(ValueError):
            proteger("texte", "")

    def test_une_cle_textuelle_hors_alphabet_est_refusee(self):
        with self.assertRaises(ValueError):
            proteger("texte", "clé")

    def test_les_types_invalides_sont_refuses(self):
        with self.assertRaises(TypeError):
            proteger(123, 1)
        with self.assertRaises(TypeError):
            proteger("texte", None)
        with self.assertRaises(TypeError):
            proteger("texte", True)


if __name__ == "__main__":
    unittest.main()
