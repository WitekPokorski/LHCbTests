#ifndef INCLUDE_RICHTBMPTHELPER_HH
#define INCLUDE_RICHTBMPTHELPER_HH 1

#include "G4MaterialPropertiesTable.hh"

#include <algorithm>
#include <numeric>
#include <vector>

// Geant4 >= 11 requires material property vectors to be given in increasing
// photon energy. Many RichTb tables are defined in increasing wavelength
// (i.e. decreasing energy), so sort the (energy, value) pairs before adding.
inline G4MaterialPropertyVector *RichTbAddProperty(G4MaterialPropertiesTable *mpt, const char *key,
                                                   const G4double *energies, const G4double *values,
                                                   G4int n, G4bool createNewKey = false) {
  std::vector<std::size_t> idx(n);
  std::iota(idx.begin(), idx.end(), 0);
  std::stable_sort(idx.begin(), idx.end(), [&](std::size_t a, std::size_t b) { return energies[a] < energies[b]; });
  std::vector<G4double> e(n), v(n);
  for (G4int i = 0; i < n; ++i) {
    e[i] = energies[idx[i]];
    v[i] = values[idx[i]];
  }
  return mpt->AddProperty(key, e, v, createNewKey);
}

#endif // INCLUDE_RICHTBMPTHELPER_HH
