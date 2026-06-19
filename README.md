# digi-badge_2026
Docs and other ressources about the Furvaria 2026 digibadge

In the directories you'll find the source files. 

Currently, only the Touch driver is given, because it was a pain figuring it out.

The publically available datasheet mentions features and registers that are not functional. 
It can only detect up to two touches, no gestures.

Specs: 

ESP32-S3 with 8MB OPI PSRAM in-package

16MB Flash QIO 80MHz

Pin Out:
<table>
  <tr>
    <th>ESP Pin</th>
    <th>Type</th>
    <th>Description</th>
  </tr>
  <tr>
    <td>10</td>
    <td>LCD CS</td>
     <td rowspan="5">Display Controller: ILI9341V, 240x320px, 2.8"</td>
  </tr>
  <tr>
    <td>11</td>
    <td>LCD MOSI</td>
  </tr>
   <tr>
    <td>12</td>
    <td>LCD SCK</td>
  </tr>
   <tr>
    <td>13</td>
    <td>LCD MISO</td>
  </tr>
   <tr>
    <td>46</td>
    <td>LCD D/C̄</td>
  </tr>
   <tr>
    <td>45</td>
    <td>LCD Backlight</td>
     <td>4 LEDs in parallel, Common Anode, 80mA total</td>
  </tr>
</tr>
  <tr>
    <td>15</td>
    <td>Touch I2C SCL</td>
     <td rowspan="2">Touch Controller: FT6336G.<br>4k7 pullups on board.</td>
  </tr>
  <tr>
    <td>16</td>
    <td>Touch I2C SDA</td>
  </tr>
   <tr>
    <td>17</td>
    <td>Touch ISR</td>
    <td>Low pulse if touch detected</td>
  </tr>
   <tr>
    <td>18</td>
    <td>Touch Reset</td>
    <td>active low</td>
  </tr>
  <tr>
    <td>38</td>
    <td>SDIO CLK</td>
     <td rowspan="6">Micro SD Card<br>Each SDIO Line has a 10k Pullup</td>
  </tr>
  <tr>
    <td>40</td>
    <td>SDIO CMD</td>
  </tr>
   <tr>
    <td>39</td>
    <td>SDIO D0</td>
  </tr>
   <tr>
    <td>41</td>
    <td>SDIO D1</td>
  </tr>
   <tr>
    <td>48</td>
    <td>SDIO D2</td>
  </tr>
   <tr>
    <td>47</td>
    <td>SDIO D3</td>
  </tr>
   <td>1</td>
    <td>Codec EN</td>
    <td rowspan="6">ES8311 I2S Audio Codec<br>Output through "8002E" 2W/4Ohm Amplifier<br> Also decodes Microphone </td>
  </tr>
  <tr>
    <td>4</td>
    <td>Codec I2S MCLK</td>
  </tr>
   <tr>
    <td>5</td>
    <td>Codec I2S SCLK</td>
  </tr>
   <tr>
    <td>6</td>
    <td>Codec I2S DOUT</td>
  </tr>
   <tr>
    <td>7</td>
    <td>Codec I2S LRCLK</td>
  </tr>
   <tr>
    <td>8</td>
    <td>Codec I2S DIN</td>
  </tr>
   </tr>
   <td>RXD0(43)</td>
   <td>UART RX</td>
  </tr>
  <tr>
    <td>TXD0(44)</td>
    <td>UART TX</td>
  </tr>
  <tr>
   <td>19</td>
   <td>USB D-</td>
   <td rowspan="2">Direct connection to the USB Port </td>
  </tr>
  <tr>
   <td>20</td>
   <td>USB D+</td>
  </tr>
  <tr>
    <td>42</td>
    <td>Single Wire RGB LED</td>
  </tr>
   <tr>
    <td>9</td>
    <td>Battery </td>
    <td>Voltage Sense through 2x20kOhm voltage divider<br>Charging IC: Like LTC4054-4.2, probably HM4054H<br>Charing current set to about 300mA</td>
  </tr>
</table>