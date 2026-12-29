"""Tests de la protection par échange de paires."""

import unittest

from Proteger import proteger


class ProtegerTest(unittest.TestCase):

    def test_echange_les_paires_de_lettres(self):
        self.assertEqual(proteger("ABCDEF"), "BADCFE")

    def test_conserve_la_casse(self):
        self.assertEqual(proteger("AbZz"), "BaYy")

    def test_conserve_les_caracteres_hors_alphabet(self):
        texte = "Bonjour 123 ! éà ç €\n"
        resultat = "Apmipvq 123 ! éà ç €\n"

        self.assertEqual(proteger(texte), resultat)

    def test_protege_les_26_lettres(self):
        alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        resultat = proteger(alphabet)

        self.assertEqual(resultat, "BADCFEHGJILKNMPORQTSVUXWZY")
        self.assertEqual(len(set(resultat)), 26)

    def test_accepte_un_texte_vide(self):
        self.assertEqual(proteger(""), "")

    def test_refuse_un_type_invalide(self):
        with self.assertRaises(TypeError):
            proteger(123)


if __name__ == "__main__":
    unittest.main()
