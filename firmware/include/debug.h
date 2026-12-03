#define DEBUG

#ifdef DEBUG
#define DEBUGPRINT(X) Serial.print(X);
#define DEBUGPRINTLN(X) Serial.println(X);

#else
#define DEBUGPRINT(X) // nothing
#define DEBUGPRINTLN(X)
#endif