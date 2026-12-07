#include "timezone.h"

#include <cstring>

namespace {

// A ordem e a do <select>: Brasilia primeiro porque e o fuso da maioria das unidades, e a
// primeira entrada tambem e o default de fabrica.
const TimezoneOption kOptions[] = {
    {"BRT3", "Brasília (UTC-3)"},
    {"AMT4", "Manaus (UTC-4)"},
    {"ACT5", "Acre (UTC-5)"},
    {"FNT2", "Fernando de Noronha (UTC-2)"},
};

// Valores gravados na NVS antes da correcao, na forma POSIX com nome entre colchetes. O
// newlib do ESP-IDF nao entende os colchetes: le o nome como "<" e "-03" como deslocamento
// a leste, e a hora sai invertida (Brasilia aparecia em UTC+3, 6 h adiantada).
struct LegacyTimezone {
  const char* legacy;
  const char* posix;
};

const LegacyTimezone kLegacy[] = {
    {"<-03>3", "BRT3"},
    {"<-04>4", "AMT4"},
    {"<-05>5", "ACT5"},
    {"<-02>2", "FNT2"},
};

const size_t kOptionCount = sizeof(kOptions) / sizeof(kOptions[0]);

}  // namespace

const char* const kDefaultTimezone = kOptions[0].posix;

const TimezoneOption* timezoneOptions() {
  return kOptions;
}

size_t timezoneOptionCount() {
  return kOptionCount;
}

const char* timezoneLabel(const String& posix) {
  for (size_t i = 0; i < kOptionCount; ++i) {
    if (posix == kOptions[i].posix) return kOptions[i].label;
  }
  return nullptr;
}

bool isKnownTimezone(const String& posix) {
  return timezoneLabel(posix) != nullptr;
}

String normalizeLegacyTimezone(const String& stored) {
  for (const LegacyTimezone& entry : kLegacy) {
    if (stored == entry.legacy) return String(entry.posix);
  }
  return stored;
}
