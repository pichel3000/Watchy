// Watchy Royale: the original layout. The dial and panels are still empty.
void WatchyBrain::drawRoyale(int variant) {
  const uint16_t back = variant == 0 ? GxEPD_WHITE : GxEPD_BLACK;
  const uint16_t ink  = variant == 0 ? GxEPD_BLACK : GxEPD_WHITE;
  display.fillScreen(back);
  display.drawBitmap(0, 0, royale_background, 200, 200, back, ink);
}
