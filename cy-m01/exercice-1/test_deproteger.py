"""Tests de la déprotection par échange de paires."""

import unittest

from Proteger import proteger
from Deproteger import deproteger


class DeprotegerTest(unittest.TestCase):

    def test_deprotege_les_paires_de_lettres(self):
        self.assertEqual(deproteger("BADCFE"), "ABCDEF")

    def test_conserve_la_casse(self):
        self.assertEqual(deproteger("BaYy"), "AbZz")

    def test_conserve_les_caracteres_hors_alphabet(self):
        texte = "Apmipvq 123 ! éà ç €\n"
        resultat = "Bonjour 123 ! éà ç €\n"

        self.assertEqual(deproteger(texte), resultat)

    def test_retrouve_les_26_lettres(self):
        alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        protege = proteger(alphabet)

        self.assertEqual(deproteger(protege), alphabet)

    def test_regle_d_or_aller_retour(self):
        message = "Bonjour Nairobi ! 123"
        protege = proteger(message)

        self.assertEqual(deproteger(protege), message)

    def test_accepte_un_texte_vide(self):
        self.assertEqual(deproteger(""), "")

    def test_refuse_un_type_invalide(self):
        with self.assertRaises(TypeError):
            deproteger(123)


if __name__ == "__main__":
    unittest.main()
