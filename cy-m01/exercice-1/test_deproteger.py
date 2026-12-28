
"""Tests de la déprotection bijective."""

import unittest

from Proteger import proteger
from Deproteger import deproteger


class DeprotegerTest(unittest.TestCase):

    def test_inverse_le_decalage_cesar(self):
        self.assertEqual(deproteger("BcAa", 1), "AbZz")

    def test_inverse_une_cle_vigenere(self):
        self.assertEqual(deproteger("CMG", "CLE"), "ABC")

    def test_conserve_les_caracteres_hors_alphabet(self):
        texte = "Bonjour 123 ! éà ç €\n"
        protege = proteger(texte, 5)
        self.assertEqual(deproteger(protege, 5), texte)

    def test_les_caracteres_hors_alphabet_ne_consomment_pas_la_cle(self):
        self.assertEqual(deproteger("B é D", "BC"), "A é B")

    def test_conserve_la_casse(self):
        self.assertEqual(deproteger("BcAa", 1), "AbZz")

    def test_accepte_une_cle_negative(self):
        self.assertEqual(deproteger("Z", -1), "A")

    def test_accepte_un_texte_vide(self):
        self.assertEqual(deproteger("", 3), "")

    def test_refuse_une_cle_vide(self):
        with self.assertRaises(ValueError):
            deproteger("texte", "")

    def test_refuse_une_cle_textuelle_invalide(self):
        with self.assertRaises(ValueError):
            deproteger("texte", "clé")

    def test_refuse_les_types_invalides(self):
        with self.assertRaises(TypeError):
            deproteger(123, 1)

        with self.assertRaises(TypeError):
            deproteger("texte", None)

        with self.assertRaises(TypeError):
            deproteger("texte", True)

    def test_regle_d_or_avec_cle_entiere(self):
        message = "Bonjour Nairobi ! 123 😊"
        cle = 7

        protege = proteger(message, cle)

        self.assertEqual(
            deproteger(protege, cle),
            message
        )

    def test_regle_d_or_avec_cle_textuelle(self):
        message = "Bonjour Nairobi ! 123 😊"
        cle = "AFRIQUE"

        protege = proteger(message, cle)

        self.assertEqual(
            deproteger(protege, cle),
            message
        )


if __name__ == "__main__":
    unittest.main()
