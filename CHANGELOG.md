Je nutné zmínit neúplnou rovnost s automatem definujícího chování v zadání. Jedná se o závěrečný stav,
ve kterém dle automatu by měla klientská aplikace setrvat po nějakou dobu a zachytit pakety, ale na ty
již není odeslána žádná odpověď. Nikde tedy nebylo uvedeno, jak dlouho by měla klientská aplikace čekat,
a tak jsem se rozhodl, že jakmile klient odešle spolehlivě potvrzenou zprávu BYE, bude spojení a klient
neodkladně ukončeno. Tuto vlastnost by již měl zajistit operační systém.