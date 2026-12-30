# COINWOW Core v1.0.1 — release notes

Downloads: https://github.com/COINWOW/COINWOW/releases/tag/v1.0.1

Website: https://coinwow.ca  
Community (Discord): https://discord.gg/vn4dKwfrHM

## Compatibility

- **Same network, same chain.** No consensus, wallet-format or network
  change since v1.0.0. v1.0.0 and v1.0.1 nodes interoperate.
- **User agent** is now `/WOW:1.0.1/`.

## Changes since v1.0.0

- Payment requests now use web links. The QR code and URI shown in the
  Receive tab are `https://app.coinwow.ca/pay?to=<address>&amount=<n>`
  (with optional `label` and `message`), so a phone without COINWOW installed
  lands on a download page instead of an unknown link.
- COINWOW Core accepts these links: File > Open URI and the command line
  take both the new web links and the old `coinwow:` URIs.
- The `coinwow:` URI scheme keeps working.
