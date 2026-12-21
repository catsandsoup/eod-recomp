# Native livery gallery service

The gallery is a separate C++20 service. It does not change the game relay or require creator authentication for local editing. Enable the client transport through libcurl or native Windows WinHTTP and configure `EOD_GALLERY_ENDPOINT` to the deployed HTTPS base URL. An unset endpoint leaves the game in independent local/cache mode. The native client also accepts an explicit loopback HTTP endpoint for developer testing.

## Hosting contract

Build target `eod_gallery_service`. The service accepts a storage directory and a loopback port, e.g.

```sh
eod_gallery_service /srv/eod/gallery 27017
```

Terminate HTTPS with the hosting reverse proxy and route the gallery API to that loopback listener. Set `EOD_GALLERY_ADMIN_TOKEN` in the service environment to a distinct, randomly generated moderator credential. Keep that credential out of game/build configuration. Rate limit account registration and uploads at the reverse proxy. The game must use the HTTPS public endpoint; direct loopback HTTP is for development only.

The service stores creator account token digests and publication metadata in atomic `gallery.json`, and immutable verified content-addressed `.eodlivery` packages beneath `livery_share/cache/`. One service process owns the store. Back up both the metadata and content directories together. If the storage volume fails, the game remains able to open local and cached designs. Gallery publication never changes a race or vehicle binding.

## API

| Method and path | Behaviour |
|---|---|
| `POST /v1/creators` | Register a unique creator alias and issue a private creator token. |
| `GET /v1/creator` | Validate a Bearer token and return its creator identity. |
| `GET /v1/creator/listings` | Return the signed-in creator’s published, pending, private and declined revisions. |
| `GET /v1/listings?stem=&layout=&query=&creator=&finish=&sort=&offset=` | Browse approved public compatible listings, including creator and finish filters, package byte size, 48-result pages and total. Sort with `newest`, `title`, `creator`, or `most_liked`. |
| `POST /v1/revisions?revision=&visibility=&rights_ack=` | Authenticated binary upload. Validate the content digest, layout and remix lineage. Public/unlisted publication requires an explicit artwork sharing acknowledgement and stays pending moderation. |
| `GET /v1/previews/<sha256>` | Fetch a bounded, package-derived preview PNG for an accessible published revision. Listings advertise SHA-256, exact size and material properties; the client checks digest and decoded dimensions before caching independently of full design packages. |
| `GET /v1/revisions/<sha256>` | Download a published immutable revision. Private revisions require the owner's token. |
| `POST /v1/likes` | Signed-in creator sets or removes their like on an accessible published revision. JSON body contains `revision` and boolean `liked`. Counts are persisted and mutations are idempotent. |
| `POST /v1/reports` | Register a creator's bounded reason against an accessible revision. |
| `POST /v1/unlist` | Listing owner makes a revision private. |
| `GET /v1/moderation` / `POST /v1/moderation` | Moderator-only review queue and publish/decline decisions. |

Finish browsing uses material-effect flags and exact native finish presets; custom material settings have a separate `custom` category, and legacy non-PBR packages use `classic`. Existing valid packages are backfilled from the immutable cache. Likes are counted from unique signed-in creator identities; local Favorites are stored separately in the player’s local library preferences.

Each upload is a SHA-256-addressed livery package with an explicit baked-only or editable-remix permission. Shared source is verified before caching. Baked-only transfers carry flattened paint and material values. Editable exports embed artwork and preserve lineage. Updates retain the previous immutable revision and only supersede its public listing after the new revision passes moderation. The client verifies the exact expected digest after downloading. Import and application are separate player decisions.

## Verification

`PaintGalleryService` starts the actual native HTTP service on an ephemeral loopback port and uses the game client to exercise registration, publication, moderation, search and filtering, size metadata, sort order, persisted likes, local favorites, verified download, import, attribution, reporting and unlisting. `PaintLibrary` verifies local inventory, baked/editable package contents, layout compatibility, no-clobber export and content hash validation. A public deployment and production identity recovery, operational rate limits and moderation staffing still require setup before opening the service to players.
