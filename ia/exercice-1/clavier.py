
"""Clavier prédictif interactif."""

from pathlib import Path
from modele import Modele, charger_corpus, nettoyer


DOSSIER_CORPUS = Path(__file__).resolve().parent / "corpus"


def main():

    if not DOSSIER_CORPUS.is_dir():
        raise SystemExit(
            f"Dossier du corpus introuvable : {DOSSIER_CORPUS}"
        )

    # Initialisation du modèle.
    modele = Modele()

    # Chargement des phrases du corpus.
    nb_phrases = charger_corpus(modele, DOSSIER_CORPUS)

    print("=== Clavier prédictif ===")
    print(f"Corpus chargé : {nb_phrases} phrases.")
    print("Tapez /quitter pour arrêter.")

    try:

        while True:

            # Saisie du message utilisateur.
            message = input("\nMessage : ")

            if message.strip().lower() == "/quitter":
                break

            # Nettoyage du message.
            mots = nettoyer(message)

            if not mots:
                print("Veuillez saisir au moins un mot.")
                continue

            # Récupération du dernier mot.
            dernier_mot = mots[-1]

            # Récupération des trois meilleures propositions.
            propositions = modele.propositions(
                dernier_mot,
                nombre=3
            )

            print(f"Propositions après « {dernier_mot} » :")

            if not propositions:
                print("Aucune proposition disponible.")

            else:
                for i, (mot, frequence) in enumerate(
                    propositions,
                    start=1
                ):
                    print(f"{i}. {mot} ({frequence:.1%})")

            # Validation du message avant apprentissage.
            confirmation = input(
                "Entrée pour valider et apprendre, N pour annuler : "
            ).strip().lower()

            if confirmation in ("", "o", "oui"):

                modele.apprendre(message)
                print("Message appris.")

            else:
                print("Message non appris.")

    except (EOFError, KeyboardInterrupt):
        pass

    print("\nFin du clavier prédictif.")


if __name__ == "__main__":
    main()
