# Application reference tests moved to Typelior

The synthetic DOCX generator, case expectations and Word comparison protocol now
live in [Typelior](../../../typelior/tests/reference/README.md). Run its generator
from that repository. No source is duplicated here.

Writer retains headless implementation contracts, minimal widget checks and the
installed-package consumer. End-to-end engine/view workflows and future Word and
performance qualification belong to the Typelior application repository.
