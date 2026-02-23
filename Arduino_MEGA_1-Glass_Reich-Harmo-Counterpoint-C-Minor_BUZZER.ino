// ================== PIN ==================
const int buzzerPin1 = 8; // voce principale
const int buzzerPin2 = 9; // armonizzazione

// ================== SCALA ==================
// C minore naturale
const int scaleNotes[] = {261, 293, 311, 349, 392, 415, 466, 523};
const int numNotes = sizeof(scaleNotes) / sizeof(scaleNotes[0]);

// ================== ARPEGGI ==================
int arpeggio1[4];
int arpeggio2[4];

// ================== STATO ==================
int stepIndex = 0;
int repeatCount = 0;
bool harmonyHalfTime = false;

// ================== TEMPO ==================
float bpm = 70.0;
unsigned long baseStep;
unsigned long lastStepTime = 0;
int noteDuration = 90;

// ================== FUNZIONI ==================
void newArpeggio(int *arp) {
  for (int i = 0; i < 4; i++) {
    arp[i] = scaleNotes[random(numNotes)];
  }
}

// ---- Genera nota armonizzata musicale ----
int getHarmonyNoteFromScale(int mainNote) {
  int scaleIndex = 0;
  for (int i = 0; i < numNotes; i++) {
    if (scaleNotes[i] == mainNote) {
      scaleIndex = i;
      break;
    }
  }
  int intervals[] = {1, 2, 3}; // intervalli: m3, P5, ottava
  int interval = intervals[random(0,3)];
  int harmonyIndex = scaleIndex + interval;
  if (harmonyIndex >= numNotes) harmonyIndex = numNotes - 1;
  return scaleNotes[harmonyIndex];
}

// ---- Abbellimento barocco/trillo generativo ----
void playBaroqueDecoration(int baseNote) {
  int rhythmType = random(0, 3); // 0=16esimi,1=terzinato ottavi,2=treanduesimi
  int offsets[] = {0, 1, -1, 0};
  int dur = noteDuration / 2;

  switch (rhythmType) {
    case 0: dur = noteDuration / 2; break;      // 16esimi
    case 1: dur = (noteDuration * 2) / 3; break; // terzinato ottavi
    case 2: dur = (noteDuration * 2) / 3; break; // treanduesimi
  }

  for (int i = 0; i < 4; i++) {
    int note = baseNote * 2 + offsets[i]*10; // 1 ottava sopra
    int noteDur = dur;

    // ---- Ultima nota con decay lungo 20% delle volte ----
    if (i == 3 && random(0,5) == 0) { // 20% probabilità
      noteDur = dur * 6; // freeze temporaneo / decay lungo
    }

    tone(buzzerPin2, note, noteDur);
    delay(noteDur);
  }
}

void setup() {
  pinMode(buzzerPin1, OUTPUT);
  pinMode(buzzerPin2, OUTPUT);

  randomSeed(analogRead(A0));

  baseStep = (60000.0 / bpm) / 4; // sedicesimi

  newArpeggio(arpeggio1);
  newArpeggio(arpeggio2);
}

void loop() {
  unsigned long now = millis();

  if (now - lastStepTime >= baseStep) {
    lastStepTime = now;

    int mainNote;
    bool voiceActive = false;

    // ---- VOCE PRINCIPALE ----
    if (stepIndex % 2 == 0) {
      mainNote = arpeggio1[stepIndex % 4];
      voiceActive = true;
      tone(buzzerPin1, mainNote, noteDuration);
    } else {
      mainNote = arpeggio2[(stepIndex + 1) % 4];
      voiceActive = false;
    }

    // ---- ARMONIZZAZIONE ----
    int harmonyNote = getHarmonyNoteFromScale(mainNote);
    int dur = harmonyHalfTime ? noteDuration*2 : noteDuration;

    // ---- trillo/barocco solo con 10% di probabilità ----
    if (random(0,10) == 0) {
      playBaroqueDecoration(harmonyNote);
    } else {
      tone(buzzerPin2, harmonyNote, dur);
    }

    stepIndex++;

    // ---- FINE BATTUTA ----
    if (stepIndex >= 16) {
      stepIndex = 0;
      repeatCount++;

      // cambia arpeggi ogni 2 battute
      if (repeatCount % 2 == 0) {
        newArpeggio(arpeggio1);
        newArpeggio(arpeggio2);
      }

      // half-time ogni 4 battute
      harmonyHalfTime = (repeatCount % 4 == 0);
    }
  }
}