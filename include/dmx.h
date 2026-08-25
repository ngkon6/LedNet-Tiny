/*
Copyright © 2026 ngkon

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <esp_dmx.h>

class LTDI_DMX {
  private:
    unsigned long lastUpdated;
    int pin;

  public:
    uint8_t data[DMX_PACKET_SIZE];

    LTDI_DMX(int dmx_pin);

    void init();
    void update();
};
