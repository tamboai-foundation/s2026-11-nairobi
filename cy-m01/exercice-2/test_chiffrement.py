import unittest

from chiffrement import chiffrer, dechiffrer
from methode import ALPHABET, generer_alphabet


class TestChiffrement(unittest.TestCase):

    def test_chiffrement_et_dechiffrement(self):
        message = "Bonjour, Nairobi !"
        mot_cle = "NAIROBI"

        message_chiffre = chiffrer(message, mot_cle)
        message_dechiffre = dechiffrer(message_chiffre, mot_cle)

        self.assertNotEqual(message_chiffre, message)
        self.assertEqual(message_dechiffre, message)

    def test_plusieurs_mots_cles_retrouvent_le_message_original(self):
        messages = (
            ("NAIROBI", "Le message doit etre identique."),
            ("TAMBO", "Plusieurs mots-cles sont testes."),
            ("PYTHON", "ABCDEFGHIJKLMNOPQRSTUVWXYZ"),
            ("ZEBRA", "Une phrase avec des caracteres speciaux !"),
        )

        for mot_cle, message in messages:
            with self.subTest(mot_cle=mot_cle):
                message_chiffre = chiffrer(message, mot_cle)
                message_dechiffre = dechiffrer(message_chiffre, mot_cle)

                self.assertEqual(message_dechiffre, message)

    def test_alphabets_generes_ne_contiennent_aucune_collision(self):
        mots_cles = ("NAIROBI", "TAMBO", "PYTHON", "ZEBRA")

        for mot_cle in mots_cles:
            with self.subTest(mot_cle=mot_cle):
                alphabet_substitue = generer_alphabet(mot_cle)

                self.assertEqual(len(alphabet_substitue), len(ALPHABET))
                self.assertEqual(
                    len(set(alphabet_substitue)),
                    len(ALPHABET),
                )
                self.assertEqual(set(alphabet_substitue), set(ALPHABET))

    def test_mots_cles_differents_produisent_des_alphabets_differents(self):
        alphabets = {
            generer_alphabet(mot_cle)
            for mot_cle in ("NAIROBI", "TAMBO", "PYTHON", "ZEBRA")
        }

        self.assertEqual(len(alphabets), 4)


if __name__ == "__main__":
    unittest.main()
