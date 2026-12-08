#pragma once
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include <initializer_list>
#include <string>
#include <vector>
namespace uin {
/// Identité civile d'un étudiant (agrégat : à initialiser avec des
/// initialiseurs désignés).
struct Identite {
  std::string matricule;
  std::string nom;
  std::string prenom;
};
/// Note obtenue par un étudiant dans une UE.
struct ResultatUE {
  UE ue;
  Note note;
};
/// Étudiant inscrit à l'UIN.
/// Invariants : matricule, nom et prénom non vides ; au plus un résultat par
/// code d'UE.
class Etudiant : public Personne {
public:
  [[nodiscard]] std::string_view statut() const override { return "Étudiant"; }
  /// @throws std::invalid_argument si le matricule, le nom ou le prénom est
  /// vide
  explicit Etudiant(Identite identite);
  /// Étudiant et ses premiers résultats (un résultat en double remplace le
  /// précédent).
  /// @throws std::invalid_argument si l'identité est invalide
  Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);
  [[nodiscard]] const std::string &matricule() const { return matricule_; }
  // nom(), prenom(), nomcomplet() : hérités de Personne
  void enregistrerResultat(const UE &ue, Note note);
  [[nodiscard]] const std::vector<ResultatUE> &resultats() const {
    return resultats_;
  }
  [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }
  /// @pre aDesResultats()
  [[nodiscard]] double moyenne() const;
  [[nodiscard]] int creditsObtenus() const;
  [[nodiscard]] int creditsInscrits() const;
  /// @pre aDesResultats()
  [[nodiscard]] Mention mention() const;

private:
  std::vector<ResultatUE> resultats_;
  std::string matricule_;
};
} // namespace uin
