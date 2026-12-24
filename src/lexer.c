#include "gj_internal.h"

int g_v47_dry_run_scaffold = 0;
void write_source_context(Parser *parser, size_t line, size_t column)
{
    const char *line_start = parser->source;
    const char *line_end;
    size_t current_line = 1;
    size_t visible_column = 1;
    const char *cursor;

    if (line == 0 || column == 0) {
        return;
    }
    while (current_line < line && *line_start != '\0') {
        if (*line_start++ == '\n') {
            current_line++;
        }
    }
    if (current_line != line) {
        return;
    }
    line_end = line_start;
    while (*line_end != '\0' && *line_end != '\n') {
        line_end++;
    }
    if (line_end > line_start && line_end[-1] == '\r') {
        line_end--;
    }
    fputs("  ", stderr);
    fwrite(line_start, 1, (size_t)(line_end - line_start), stderr);
    fputc('\n', stderr);
    fputs("  ", stderr);
    cursor = line_start;
    while (cursor < line_end && visible_column < column) {
        unsigned char byte = (unsigned char)*cursor;
        if (byte == '\t') {
            fputc('\t', stderr);
        } else if ((byte & 0xC0) != 0x80) {
            fputc(' ', stderr);
        }
        cursor++;
        while (cursor < line_end &&
               ((unsigned char)*cursor & 0xC0) == 0x80) {
            cursor++;
        }
        visible_column++;
    }
    fputs("^\n", stderr);
}

const char *localized_message(Language language, MessageId message)
{
    static const char *const english_messages[] = {
        "unsupported string escape",
        "unterminated string",
        "invalid or out-of-range number",
        "unexpected character",
        "expected ')'",
        "expected a number, string, 'નકામો', or '('",
        "unary arithmetic requires a number",
        "arithmetic requires numbers",
        "division by zero",
        "expected '{' before block",
        "expected '}' after block",
        "expected ']' after list items",
        "expected '(' after 'જો'",
        "expected '(' after 'જ્યાં સુધી'",
        "expected ')' after condition",
        "condition must be a number or 'નકામો'",
        "expected a quoted message",
        "expected ';' after diagnostic",
        "could not write diagnostic",
        "expected an assignment, function, return, print, conditional, loop, import, or diagnostic statement",
        "expected ';' after expression",
        "could not write output",
        "comparisons require numbers",
        "expected '=' after variable name",
        "undefined variable",
        "out of memory while storing variable",
        "logical operators require a number or 'નકામો'",
        "expected a function name after 'કાર્ય'",
        "expected '(' after function name",
        "expected a parameter name",
        "expected ')' after function parameters",
        "expected a function body",
        "function is already declared",
        "undefined function",
        "incorrect number of function arguments",
        "parameter is already declared",
        "'પરત' can only be used inside a function",
        "out of memory while storing function",
        "out of memory while storing function arguments",
        "expected a string prompt for 'વાંચો'",
        "expected a string or list argument for 'લંબાઈ'",
        "could not read a line from standard input",
        "out of memory while storing input",
        "out of memory while creating string",
        "built-in function name cannot be declared",
        "expected one complete statement or expression per REPL line",
        "expected 'આવો' at the start of the program",
        "expected 'આવજો' at the end of the program",
        "expected end of file after 'આવજો'",
        "could not open file",
        "could not read file",
        "out of memory while reading file",
        "file contains a NUL byte",
        "could not set console output to UTF-8",
        "expected a list index",
        "cannot index a non-list value",
        "list index must be a non-negative whole number",
        "list index is out of range",
        "out of memory while storing list",
        "expected '(' after 'દરેક' or 'darek'",
        "expected a loop variable after '('",
        "expected 'માં' or 'ma' after loop variable",
        "expected an end value after '..'",
        "range bounds must be whole numbers",
        "expected a list argument for loop",
        "expected a quoted module path after 'import'",
        "expected ';' after module import",
        "circular module import detected",
        "expected a string argument for 'સંખ્યા' or 'sankhya'",
        "could not parse string as a number",
        "expected a list first argument for 'ઉમેરો' or 'umero'",
        "expected a string first argument for 'કાપો' or 'kapo'",
        "slice indices for 'કાપો' or 'kapo' must be non-negative whole numbers",
        "expected string arguments for 'શોધો' or 'shodho'",
        "start index for 'શોધો' or 'shodho' must be a non-negative whole number",
        "expected a list first argument for 'કાઢો' or 'kadho'",
        "cannot remove item from an empty list",
        "expected a string argument for case conversion",
        "expected number arguments for math function",
        "expected a list argument for 'ઉલટાવો' or 'ultavo'",
        "expected string arguments for 'ભાગ' or 'bhag'",
        "expected list and string separator arguments for 'જોડો' or 'jodo'",
        "expected a string argument for 'સાફ' or 'saf'",
        "cannot calculate square root of a negative number",
        "expected a list argument for 'ગોઠવો' or 'gothvo'",
        "expected string arguments for 'બદલો' or 'badlo'",
        "expected string arguments for prefix/suffix check",
        "expected a list first argument for 'સમાવે_છે' or 'samave_chhe'",
        "expected a string first argument for 'પુનરાવર્તન' or 'punravartan'",
        "repetition count for 'પુનરાવર્તન' or 'punravartan' must be a non-negative whole number",
        "expected a list first argument for 'ટુકડો' or 'tukdo'",
        "slice indices for 'ટુકડો' or 'tukdo' must be non-negative whole numbers",
        "expected a list first argument for 'સ્થાન' or 'sthan'",
        "start index for 'સ્થાન' or 'sthan' must be a non-negative whole number",
        "expected a list first argument for 'મૂકો' or 'muko'",
        "insert index for 'મૂકો' or 'muko' must be a non-negative whole number",
        "insert index for 'મૂકો' or 'muko' is out of range",
        "expected a string first argument for padding",
        "width for padding must be a non-negative whole number",
        "pad character for padding must be a string",
        "minimum bound cannot be greater than maximum bound for 'સીમા' or 'sima'",
        "minimum bound cannot be greater than maximum bound for 'યાદચ્છિક' or 'yadachhik'",
        "range bounds for 'યાદચ્છિક' or 'yadachhik' must be whole numbers",
        "expected list arguments for 'વિસ્તારો' or 'vistaro'",
        "logarithm argument must be greater than zero",
        "logarithm base must be greater than zero and not equal to one",
        "expected a string first argument for 'અક્ષર_કોડ' or 'akshar_kod'",
        "index for 'અક્ષર_કોડ' or 'akshar_kod' must be a non-negative whole number",
        "index for 'અક્ષર_કોડ' or 'akshar_kod' is out of range",
        "invalid Unicode code point for 'કોડ_થી_અક્ષર' or 'kod_thi_akshar'",
        "count for 'યાદી_ભરો' or 'yadi_bharo' must be a non-negative whole number",
        "expected a list argument for 'સરવાળો_યાદી' or 'sarvalo_yadi'",
        "all list items must be numbers for 'સરવાળો_યાદી' or 'sarvalo_yadi'",
        "expected a list argument for 'યાદી_ન્યૂનતમ' or 'yadi_nyunatam'",
        "cannot find minimum of an empty list",
        "all list items must be numbers for 'યાદી_ન્યૂનતમ' or 'yadi_nyunatam'",
        "expected a list argument for 'યાદી_મહત્તમ' or 'yadi_mahatam'",
        "cannot find maximum of an empty list",
        "all list items must be numbers for 'યાદી_મહત્તમ' or 'yadi_mahatam'",
        "expected a list or string first argument for 'ગણતરી' or 'ganatari'",
        "expected a string second argument when counting in a string",
        "expected a string argument for 'ડાબે_કાપો' or 'dabe_kapo'",
        "expected a string argument for 'જમણે_કાપો' or 'jamne_kapo'",
        "expected a string argument for 'વિભાજન_પંક્તિ' or 'vibhaajan_pankti'",
        "expected a string argument for 'અક્ષરો' or 'aksharo'",
        "expected a string argument for 'પર્યાવરણ' or 'paryavaran'",
        "exit code for 'બહાર' or 'bahar' must be a whole number between 0 and 255",
        "assertion failure message must be a string",
        "assertion failed",
        "expected string arguments for 'સમાવે_લખાણ' or 'samave_lakhan'",
        "expected a string file path",
        "expected string content for file operation",
        "expected ':' after dictionary key",
        "dictionary key must be a string",
        "expected an even number of key-value arguments for 'શબ્દકોશ' or 'kosh'",
        "expected a dictionary argument",
        "'અટકો' or 'atko' can only be used inside a loop",
        "'ચાલુ_રાખો' or 'chalu_rakho' can only be used inside a loop",
        "expected 'પકડો' or 'pakdo' block after 'પ્રયત્ન' or 'prayatna'",
        "expected a string argument for 'ફેંકો' or 'phenko'",
        "format for 'તારીખ' or 'tarikh' must be a string",
        "timestamp must be a number",
        "sleep duration must be a non-negative number of milliseconds",
        "expected ':' in ternary operator",
        "cannot reassign constant variable",
        "variable with this name is already declared",
        "expected a JSON string",
        "invalid JSON format",
        "expected an integer for radix conversion",
        "expected a string for radix conversion",
        "expected a function name for 'નકશો_યાદી' or 'naksho_yadi'",
        "expected a function name for 'ગાળો_યાદી' or 'gaalo_yadi'",
        "expected a function name for 'સમેટો_યાદી' or 'sameto_yadi'",
        "expected a function name for 'શોધો_યાદી' or 'shodho_yadi'",
        "expected a list for flattening",
        "expected two lists for 'ઝીપ_યાદી' or 'zip_yadi'",
        "expected a string for base64 operation",
        "invalid base64 content",
        "expected string pattern and text",
        "expected string arguments for distance calculation",
        "expected 2D numeric matrices of compatible dimensions",
        "expected class name after 'varg' or 'વર્ગ'",
        "expected property name after '.'",
        "undefined class",
        "usage: %s [--language en|gu] <source.gj> | [--language en|gu] --repl"
    };
    static const char *const gujarati_messages[] = {
        "સ્ટ્રિંગમાં આ એસ્કેપ માન્ય નથી",
        "સ્ટ્રિંગ બંધ કરેલી નથી",
        "અમાન્ય અથવા મર્યાદાથી બહારની સંખ્યા",
        "અનપેક્ષિત અક્ષર",
        "અપેક્ષિત ')'",
        "અપેક્ષિત સંખ્યા, સ્ટ્રિંગ, 'નકામો', અથવા '('",
        "યુનરી ગણિત માટે સંખ્યા જરૂરી છે",
        "ગણિત માટે સંખ્યાઓ જરૂરી છે",
        "શૂન્ય વડે ભાગી શકાતો નથી",
        "બ્લોક પહેલાં '{' અપેક્ષિત છે",
        "બ્લોક પછી '}' અપેક્ષિત છે",
        "યાદીના ઘટકો પછી ']' અપેક્ષિત છે",
        "'જો' પછી '(' અપેક્ષિત છે",
        "'જ્યાં સુધી' પછી '(' અપેક્ષિત છે",
        "શરત પછી ')' અપેક્ષિત છે",
        "શરત સંખ્યા અથવા 'નકામો' હોવી જોઈએ",
        "અવતરણ ચિહ્નોમાં સંદેશ અપેક્ષિત છે",
        "ડાયગ્નોસ્ટિક પછી ';' અપેક્ષિત છે",
        "ડાયગ્નોસ્ટિક લખી શકાયું નહીં",
        "ચલ સોંપણી, ફંક્શન, પરત, છાપો, શરત, લૂપ, આયાત, અથવા ડાયગ્નોસ્ટિક સ્ટેટમેન્ટ અપેક્ષિત છે",
        "અભિવ્યક્તિ પછી ';' અપેક્ષિત છે",
        "આઉટપુટ લખી શકાયું નહીં",
        "તુલના માટે સંખ્યાઓ જરૂરી છે",
        "ચલના નામ પછી '=' અપેક્ષિત છે",
        "અવ્યાખ્યાયિત ચલ",
        "ચલ સંગ્રહવા માટે પૂરતી મેમરી મળી નહીં",
        "તાર્કિક ઓપરેટર માટે સંખ્યા અથવા 'નકામો' જરૂરી છે",
        "'કાર્ય' પછી ફંક્શનનું નામ અપેક્ષિત છે",
        "ફંક્શનના નામ પછી '(' અપેક્ષિત છે",
        "પરિમાણનું નામ અપેક્ષિત છે",
        "ફંક્શનના પરિમાણો પછી ')' અપેક્ષિત છે",
        "ફંક્શનનું શરીર અપેક્ષિત છે",
        "ફંક્શન પહેલેથી જાહેર કરેલું છે",
        "અવ્યાખ્યાયિત ફંક્શન",
        "ફંક્શન માટે દલીલોની સંખ્યા ખોટી છે",
        "પરિમાણ પહેલેથી જાહેર કરેલું છે",
        "'પરત' નો ઉપયોગ ફક્ત ફંક્શનની અંદર થઈ શકે છે",
        "ફંક્શન સંગ્રહવા માટે પૂરતી મેમરી મળી નહીં",
        "ફંક્શનની દલીલો સંગ્રહવા માટે પૂરતી મેમરી મળી નહીં",
        "'વાંચો' માટે લખાણરૂપ સંદેશ અપેક્ષિત છે",
        "'લંબાઈ' માટે સ્ટ્રિંગ અથવા યાદીરૂપ દલીલ અપેક્ષિત છે",
        "માનક ઇનપુટમાંથી લીટી વાંચી શકાયી નહીં",
        "ઇનપુટ સંગ્રહવા માટે પૂરતી મેમરી મળી નહીં",
        "સ્ટ્રિંગ બનાવવા માટે પૂરતી મેમરી મળી નહીં",
        "આ બિલ્ટ-ઇન ફંક્શનનું નામ જાહેર કરી શકાય નહીં",
        "REPL માં દરેક લીટી પર એક પૂરું સ્ટેટમેન્ટ અથવા અભિવ્યક્તિ અપેક્ષિત છે",
        "પ્રોગ્રામની શરૂઆતમાં 'આવો' અપેક્ષિત છે",
        "પ્રોગ્રામના અંતે 'આવજો' અપેક્ષિત છે",
        "'આવજો' પછી ફાઇલનો અંત અપેક્ષિત છે",
        "ફાઇલ ખોલી શકાયી નહીં",
        "ફાઇલ વાંચી શકાયી નહીં",
        "ફાઇલ વાંચતી વખતે પૂરતી મેમરી મળી નહીં",
        "ફાઇલમાં NUL બાઇટ છે",
        "કોન્સોલનું આઉટપુટ UTF-8 પર સેટ કરી શકાયું નહીં",
        "યાદીનો અનુક્રમ અપેક્ષિત છે",
        "યાદી સિવાયના મૂલ્યને અનુક્રમિત કરી શકાતું નથી",
        "યાદીનો અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવો જોઈએ",
        "યાદીનો અનુક્રમ મર્યાદાની બહાર છે",
        "યાદી સંગ્રહવા માટે પૂરતી મેમરી મળી નહીં",
        "'દરેક' પછી '(' અપેક્ષિત છે",
        "'(' પછી લૂપનું ચલ અપેક્ષિત છે",
        "લૂપના ચલ પછી 'માં' અપેક્ષિત છે",
        "'..' પછી અંતિમ સંખ્યા અપેક્ષિત છે",
        "શ્રેણીની સીમાઓ પૂર્ણાંક હોવી જોઈએ",
        "લૂપ માટે યાદી અપેક્ષિત છે",
        "'આયાત' પછી અવતરણ ચિહ્નોમાં મોડ્યુલનો માર્ગ અપેક્ષિત છે",
        "મોડ્યુલ આયાત પછી ';' અપેક્ષિત છે",
        "ચક્રીય મોડ્યુલ આયાત મળી",
        "'સંખ્યા' માટે લખાણ દલીલ અપેક્ષિત છે",
        "લખાણને સંખ્યામાં રૂપાંતરિત કરી શકાયું નહીં",
        "'ઉમેરો' માટે પ્રથમ દલીલ યાદી હોવી જોઈએ",
        "'કાપો' માટે પ્રથમ દલીલ લખાણ હોવી જોઈએ",
        "'કાપો' માટે અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવા જોઈએ",
        "'શોધો' માટે લખાણરૂપ દલીલો અપેક્ષિત છે",
        "'શોધો' માટે શરૂઆતનો અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવો જોઈએ",
        "'કાઢો' માટે પ્રથમ દલીલ યાદી હોવી જોઈએ",
        "ખાલી યાદીમાંથી ઘટક કાઢી શકાતો નથી",
        "કેસ રૂપાંતરણ માટે લખાણ દલીલ અપેક્ષિત છે",
        "ગણિત ફંક્શન માટે સંખ્યા દલીલો જરૂરી છે",
        "'ઉલટાવો' માટે યાદી દલીલ અપેક્ષિત છે",
        "'ભાગ' માટે લખાણરૂપ દલીલો અપેક્ષિત છે",
        "'જોડો' માટે યાદી અને વિભાજક લખાણ જરૂરી છે",
        "'સાફ' માટે લખાણ દલીલ અપેક્ષિત છે",
        "ઋણ સંખ્યાનું વર્ગમૂળ કાઢી શકાતું નથી",
        "'ગોઠવો' માટે યાદી દલીલ અપેક્ષિત છે",
        "'બદલો' માટે લખાણરૂપ દલીલો અપેક્ષિત છે",
        "શરૂઆત/અંત ચકાસણી માટે લખાણરૂપ દલીલો અપેક્ષિત છે",
        "'સમાવે_છે' માટે પ્રથમ દલીલ યાદી હોવી જોઈએ",
        "'પુનરાવર્તન' માટે પ્રથમ દલીલ લખાણ હોવી જોઈએ",
        "'પુનરાવર્તન' માટે ગણતરી શૂન્ય અથવા ધન પૂર્ણાંક હોવી જોઈએ",
        "'ટુકડો' માટે પ્રથમ દલીલ યાદી હોવી જોઈએ",
        "'ટુકડો' માટે અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવા જોઈએ",
        "'સ્થાન' માટે પ્રથમ દલીલ યાદી હોવી જોઈએ",
        "'સ્થાન' માટે શરૂઆતનો અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવો જોઈએ",
        "'મૂકો' માટે પ્રથમ દલીલ યાદી હોવી જોઈએ",
        "'મૂકો' માટે ઉમેરવાનો અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવો જોઈએ",
        "'મૂકો' માટે અનુક્રમ યાદીની મર્યાદા બહાર છે",
        "પેડિંગ માટે પ્રથમ દલીલ લખાણ હોવી જોઈએ",
        "પેડિંગ માટે પહોળાઈ શૂન્ય અથવા ધન પૂર્ણાંક હોવી જોઈએ",
        "પેડિંગ માટે પેડ કેરેક્ટર લખાણ હોવું જોઈએ",
        "'સીમા' માટે ન્યૂનતમ સીમા મહત્તમ સીમા કરતાં મોટી ન હોઈ શકે",
        "'યાદચ્છિક' માટે ન્યૂનતમ સીમા મહત્તમ સીમા કરતાં મોટી ન હોઈ શકે",
        "'યાદચ્છિક' માટે સીમાઓ પૂર્ણાંક સંખ્યા હોવી જોઈએ",
        "'વિસ્તારો' માટે બંને દલીલો યાદી હોવી જોઈએ",
        "લઘુગણક માટે કિંમત શૂન્ય કરતાં મોટી હોવી જોઈએ",
        "લઘુગણક આધાર શૂન્ય કરતાં મોટો અને એક સિવાયનો હોવો જોઈએ",
        "'અક્ષર_કોડ' માટે પ્રથમ દલીલ લખાણ હોવી જોઈએ",
        "'અક્ષર_કોડ' માટે અનુક્રમ શૂન્ય અથવા ધન પૂર્ણાંક હોવો જોઈએ",
        "'અક્ષર_કોડ' માટે અનુક્રમ લખાણની મર્યાદા બહાર છે",
        "'કોડ_થી_અક્ષર' માટે અમાન્ય યુનિકોડ કોડ પોઈન્ટ",
        "'યાદી_ભરો' માટે ગણતરી શૂન્ય અથવા ધન પૂર્ણાંક હોવી જોઈએ",
        "'સરવાળો_યાદી' માટે યાદી દલીલ અપેક્ષિત છે",
        "'સરવાળો_યાદી' માટે યાદીના તમામ ઘટકો સંખ્યા હોવા જોઈએ",
        "'યાદી_ન્યૂનતમ' માટે યાદી દલીલ અપેક્ષિત છે",
        "ખાલી યાદીમાંથી ન્યૂનતમ શોધી શકાતું નથી",
        "'યાદી_ન્યૂનતમ' માટે તમામ ઘટકો સંખ્યા હોવા જોઈએ",
        "'યાદી_મહત્તમ' માટે યાદી દલીલ અપેક્ષિત છે",
        "ખાલી યાદીમાંથી મહત્તમ શોધી શકાતું નથી",
        "'યાદી_મહત્તમ' માટે તમામ ઘટકો સંખ્યા હોવા જોઈએ",
        "'ગણતરી' માટે પ્રથમ દલીલ યાદી અથવા લખાણ હોવી જોઈએ",
        "લખાણમાં ગણતરી કરતી વખતે બીજી દલીલ લખાણ હોવી જોઈએ",
        "'ડાબે_કાપો' માટે લખાણ દલીલ અપેક્ષિત છે",
        "'જમણે_કાપો' માટે લખાણ દલીલ અપેક્ષિત છે",
        "'વિભાજન_પંક્તિ' માટે લખાણ દલીલ અપેક્ષિત છે",
        "'અક્ષરો' માટે લખાણ દલીલ અપેક્ષિત છે",
        "'પર્યાવરણ' માટે લખાણ દલીલ અપેક્ષિત છે",
        "'બહાર' માટે એક્ઝિટ કોડ ૦ અને ૨૫૫ વચ્ચેનો પૂર્ણ આંક હોવો જોઈએ",
        "ચકાસણી નિષ્ફળતા સંદેશ લખાણ હોવો જોઈએ",
        "ચકાસણી નિષ્ફળ ગઈ",
        "'સમાવે_લખાણ' માટે લખાણ દલીલો અપેક્ષિત છે",
        "ફાઇલ પાથ માટે લખાણ હોવું જરૂરી છે",
        "ફાઇલ સામગ્રી માટે લખાણ હોવું જરૂરી છે",
        "શબ્દકોશ ચાવી પછી ':' અપેક્ષિત છે",
        "શબ્દકોશની ચાવી લખાણ હોવી જોઈએ",
        "'શબ્દકોશ' માટે બેકી સંખ્યામાં ચાવી-મૂલ્ય દલીલો અપેક્ષિત છે",
        "શબ્દકોશ દલીલ અપેક્ષિત છે",
        "'અટકો' નો ઉપયોગ ફક્ત લૂપની અંદર થઈ શકે છે",
        "'ચાલુ_રાખો' નો ઉપયોગ ફક્ત લૂપની અંદર થઈ શકે છે",
        "'પ્રયત્ન' બ્લોક પછી 'પકડો' બ્લોક અપેક્ષિત છે",
        "'ફેંકો' માટે લખાણ દલીલ અપેક્ષિત છે",
        "'તારીખ' માટે ફોર્મેટ લખાણ હોવું જોઈએ",
        "સમયમુદ્રા સંખ્યા હોવી જોઈએ",
        "વિરામ સમય મિલિસેકન્ડ્સમાં અનૃણ સંખ્યા હોવી જોઈએ",
        "ત્રિપદી શરતમાં ':' અપેક્ષિત છે",
        "અચળ ચલને ફરીથી બદલી શકાતો નથી",
        "આ નામવાળો ચલ પહેલેથી ઘોષિત થયેલ છે",
        "જેસન લખાણ અપેક્ષિત છે",
        "અમાન્ય જેસન રચના",
        "સંખ્યા રૂપાંતરણ માટે પૂર્ણાંક અપેક્ષિત છે",
        "રૂપાંતરણ માટે લખાણ અપેક્ષિત છે",
        "'નકશો_યાદી' માટે કાર્ય અપેક્ષિત છે",
        "'ગાળો_યાદી' માટે કાર્ય અપેક્ષિત છે",
        "'સમેટો_યાદી' માટે કાર્ય અપેક્ષિત છે",
        "'શોધો_યાદી' માટે કાર્ય અપેક્ષિત છે",
        "ચપટી યાદી માટે યાદી અપેક્ષિત છે",
        "'ઝીપ_યાદી' માટે બે યાદીઓ અપેક્ષિત છે",
        "બેઝ૬૪ માટે લખાણ અપેક્ષિત છે",
        "અમાન્ય બેઝ૬૪ સામગ્રી",
        "પેટર્ન શોધ માટે લખાણ અપેક્ષિત છે",
        "અંતર ગણતરી માટે લખાણ દલીલો અપેક્ષિત છે",
        "સુસંગત પરિમાણવાળા મેટ્રિક્સ અપેક્ષિત છે",
        "'વર્ગ' પછી વર્ગનું નામ અપેક્ષિત છે",
        "'.' પછી ગુણધર્મનું નામ અપેક્ષિત છે",
        "અવ્યાખ્યાયિત વર્ગ",
        "ઉપયોગ: %s [--language en|gu] <source.gj> | [--language en|gu] --repl"
    };

    if (language == LANGUAGE_GUJARATI) {
        return gujarati_messages[message];
    }
    return english_messages[message];
}



char *copy_token_string(Parser *parser, Token token)
{
    char *copy = (char *)malloc(token.string_length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, parser->source + token.string_offset, token.string_length);
    copy[token.string_length] = '\0';
    return copy;
}

void report_error(Parser *parser, size_t line, size_t column,
                         MessageId message)
{
    if (parser->in_try) {
        if (!parser->error_caught) {
            const char *msg_str = localized_message(parser->language, message);
            free(parser->last_error_message);
            parser->last_error_message = copy_string(msg_str);
            parser->error_caught = 1;
        }
        return;
    }
    if (!parser->failed) {
        const char *label = parser->language == LANGUAGE_GUJARATI ?
                            "ભૂલ" : "error";
        fprintf(stderr, "%s:%zu:%zu: %s: %s\n",
                parser->filename, line, column, label,
                localized_message(parser->language, message));
        write_source_context(parser, line, column);
    }
    parser->failed = 1;
}

void report_runtime_error(Parser *parser, Token token,
                                 MessageId message, int execute)
{
    if (execute) {
        report_error(parser, token.line, token.column, message);
    }
}

static char peek(const Parser *parser)
{
    return parser->source[parser->offset];
}

static char peek_next(const Parser *parser)
{
    if (peek(parser) == '\0') {
        return '\0';
    }
    return parser->source[parser->offset + 1];
}

static char advance_char(Parser *parser)
{
    char character = parser->source[parser->offset];
    if (character != '\0') {
        parser->offset++;
        if (character == '\n') {
            parser->line++;
            parser->column = 1;
        } else if (((unsigned char)character & 0xC0) != 0x80) {
            parser->column++;
        }
    }
    return character;
}

static int is_identifier_start(char character)
{
    unsigned char byte = (unsigned char)character;
    return (byte >= 'a' && byte <= 'z') ||
           (byte >= 'A' && byte <= 'Z') ||
           byte == '_' || byte >= 0x80;
}

static int is_identifier_continue(char character)
{
    unsigned char byte = (unsigned char)character;
    return is_identifier_start(character) ||
           (byte >= '0' && byte <= '9');
}

static int keyword_matches(const Parser *parser, const char *keyword)
{
    size_t length = strlen(keyword);
    return strncmp(parser->source + parser->offset, keyword, length) == 0 &&
           !is_identifier_continue(parser->source[parser->offset + length]);
}

static void skip_whitespace_and_comments(Parser *parser)
{
    for (;;) {
        char character = peek(parser);
        if (character == ' ' || character == '\t' ||
            character == '\r' || character == '\n') {
            advance_char(parser);
        } else if (character == '/' && peek_next(parser) == '/') {
            while (peek(parser) != '\0' && peek(parser) != '\n') {
                advance_char(parser);
            }
        } else {
            return;
        }
    }
}

Token make_token(TokenKind kind, size_t line, size_t column)
{
    Token token;
    token.kind = kind;
    token.number = 0.0;
    token.string_offset = 0;
    token.string_length = 0;
    token.source_offset = 0;
    token.line = line;
    token.column = column;
    return token;
}

Token scan_token(Parser *parser)
{
    static const struct {
        const char *text;
        TokenKind kind;
    } keywords[] = {
        {"નહિતર જો", TOKEN_ELSE_IF},
        {"ઘાતક ભૂલ", TOKEN_FATAL_ERROR},
        {"નહિતર", TOKEN_ELSE},
        {"અથવા", TOKEN_OR},
        {"ચેતવણી", TOKEN_WARNING},
        {"કાર્ય", TOKEN_FUNCTION},
        {"આવજો", TOKEN_END},
        {"જ્યાં સુધી", TOKEN_WHILE},
        {"છાપો", TOKEN_PRINT},
        {"આવો", TOKEN_START},
        {"નહીં", TOKEN_NOT},
        {"નકામો", TOKEN_NULL},
        {"ભૂલ", TOKEN_ERROR},
        {"પરત", TOKEN_RETURN},
        {"જો", TOKEN_IF},
        {"અને", TOKEN_AND},
        {"nahitar_jo", TOKEN_ELSE_IF},
        {"ghatak_bhul", TOKEN_FATAL_ERROR},
        {"jya_sudhi", TOKEN_WHILE},
        {"chetavani", TOKEN_WARNING},
        {"aavjo", TOKEN_END},
        {"દરેક", TOKEN_FOR},
        {"માં", TOKEN_IN},
        {"chhapo", TOKEN_PRINT},
        {"nahitar", TOKEN_ELSE},
        {"athva", TOKEN_OR},
        {"nakamo", TOKEN_NULL},
        {"kary", TOKEN_FUNCTION},
        {"parat", TOKEN_RETURN},
        {"aavo", TOKEN_START},
        {"ane", TOKEN_AND},
        {"nahi", TOKEN_NOT},
        {"bhul", TOKEN_ERROR},
        {"jo", TOKEN_IF},
        {"darek", TOKEN_FOR},
        {"ma", TOKEN_IN},
        {"આયાત", TOKEN_IMPORT},
        {"aayat", TOKEN_IMPORT},
        {"import", TOKEN_IMPORT},
        {"ચાલુ_રાખો", TOKEN_CONTINUE},
        {"chalu_rakho", TOKEN_CONTINUE},
        {"આગળ", TOKEN_CONTINUE},
        {"aagal", TOKEN_CONTINUE},
        {"અટકો", TOKEN_BREAK},
        {"atko", TOKEN_BREAK},
        {"પ્રયત્ન", TOKEN_TRY},
        {"prayatna", TOKEN_TRY},
        {"પકડો", TOKEN_CATCH},
        {"pakdo", TOKEN_CATCH},
        {"અચળ", TOKEN_CONST},
        {"achala", TOKEN_CONST},
        {"const", TOKEN_CONST},
        {"વર્ગ", TOKEN_CLASS},
        {"varg", TOKEN_CLASS},
        {"class", TOKEN_CLASS},
        {"નવું", TOKEN_NEW},
        {"navu", TOKEN_NEW},
        {"new", TOKEN_NEW},
        {"અનુકરણ", TOKEN_EXTENDS},
        {"anukaran", TOKEN_EXTENDS},
        {"extends", TOKEN_EXTENDS},
        {"રચના", TOKEN_CONSTRUCTOR},
        {"rachna", TOKEN_CONSTRUCTOR},
        {"constructor", TOKEN_CONSTRUCTOR},
        /* === v2.0.0 Universal Standard English Keywords === */
        {"function", TOKEN_FUNCTION},
        {"print", TOKEN_PRINT},
        {"else if", TOKEN_ELSE_IF},
        {"elif", TOKEN_ELSE_IF},
        {"else", TOKEN_ELSE},
        {"if", TOKEN_IF},
        {"while", TOKEN_WHILE},
        {"for", TOKEN_FOR},
        {"in", TOKEN_IN},
        {"return", TOKEN_RETURN},
        {"break", TOKEN_BREAK},
        {"continue", TOKEN_CONTINUE},
        {"try", TOKEN_TRY},
        {"catch", TOKEN_CATCH},
        {"and", TOKEN_AND},
        {"or", TOKEN_OR},
        {"not", TOKEN_NOT},
        {"null", TOKEN_NULL},
        {"start", TOKEN_START},
        {"begin", TOKEN_START},
        {"end", TOKEN_END},
        {"finish", TOKEN_END},
        {"true", TOKEN_TRUE},
        {"false", TOKEN_FALSE},
        {"સત્ય", TOKEN_TRUE},
        {"અસત્ય", TOKEN_FALSE},
        {"satya", TOKEN_TRUE},
        {"asatya", TOKEN_FALSE}
    };
    Token token;
    size_t start;
    size_t keyword_index;
    char character;

    skip_whitespace_and_comments(parser);
    token = make_token(TOKEN_EOF, parser->line, parser->column);
    token.source_offset = parser->offset;
    character = peek(parser);
    if (character == '\0') {
        return token;
    }

    for (keyword_index = 0;
         keyword_index < sizeof(keywords) / sizeof(keywords[0]);
         keyword_index++) {
        size_t length;
        if (!keyword_matches(parser, keywords[keyword_index].text)) {
            continue;
        }
        length = strlen(keywords[keyword_index].text);
        while (length > 0) {
            advance_char(parser);
            length--;
        }
        token.kind = keywords[keyword_index].kind;
        return token;
    }
    if (is_identifier_start(character)) {
        size_t identifier_start = parser->offset;
        while (is_identifier_continue(peek(parser))) {
            advance_char(parser);
        }
        token.kind = TOKEN_IDENTIFIER;
        token.string_offset = identifier_start;
        token.string_length = parser->offset - identifier_start;
        return token;
    }
    if (character == '"') {
        size_t string_start;
        advance_char(parser);
        string_start = parser->offset;
        while (peek(parser) != '\0' && peek(parser) != '"') {
            if (peek(parser) == '\\') {
                advance_char(parser);
                if (peek(parser) == '\0') {
                    break;
                }
                if (peek(parser) != '"' && peek(parser) != '\\' &&
                    peek(parser) != 'n' && peek(parser) != 'r' &&
                    peek(parser) != 't') {
                    report_error(parser, parser->line, parser->column,
                                 MESSAGE_UNSUPPORTED_STRING_ESCAPE);
                    token.kind = TOKEN_INVALID;
                    return token;
                }
            }
            advance_char(parser);
        }
        if (peek(parser) != '"') {
            report_error(parser, token.line, token.column,
                         MESSAGE_UNTERMINATED_STRING);
            token.kind = TOKEN_INVALID;
            return token;
        }
        token.kind = TOKEN_STRING;
        token.string_offset = string_start;
        token.string_length = parser->offset - string_start;
        advance_char(parser);
        return token;
    }

    if ((character >= '0' && character <= '9') ||
        (character == '.' && peek_next(parser) >= '0' &&
         peek_next(parser) <= '9')) {
        char *end;
        start = parser->offset;
        errno = 0;
        token.number = strtod(parser->source + start, &end);
        if (end == parser->source + start || errno == ERANGE) {
            report_error(parser, token.line, token.column,
                         MESSAGE_INVALID_NUMBER);
            token.kind = TOKEN_INVALID;
            return token;
        }
        if (end > parser->source + start && end[-1] == '.' && *end == '.') {
            end--;
        }
        while (parser->source + parser->offset < end) {
            advance_char(parser);
        }
        token.kind = TOKEN_NUMBER;
        return token;
    }

    advance_char(parser);
    switch (character) {
    case '+':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_PLUS_EQUAL;
        } else {
            token.kind = TOKEN_PLUS;
        }
        break;
    case '-':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_MINUS_EQUAL;
        } else {
            token.kind = TOKEN_MINUS;
        }
        break;
    case '*':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_STAR_EQUAL;
        } else {
            token.kind = TOKEN_STAR;
        }
        break;
    case '/':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_SLASH_EQUAL;
        } else {
            token.kind = TOKEN_SLASH;
        }
        break;
    case '%':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_PERCENT_EQUAL;
        } else {
            token.kind = TOKEN_PERCENT;
        }
        break;
    case '?':
        token.kind = TOKEN_QUESTION;
        break;
    case '=':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_EQUAL_EQUAL;
        } else {
            token.kind = TOKEN_EQUAL;
        }
        break;
    case '!':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_BANG_EQUAL;
        } else {
            report_error(parser, token.line, token.column,
                         MESSAGE_UNEXPECTED_CHARACTER);
            token.kind = TOKEN_INVALID;
        }
        break;
    case '<':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_LESS_EQUAL;
        } else {
            token.kind = TOKEN_LESS;
        }
        break;
    case '>':
        if (peek(parser) == '=') {
            advance_char(parser);
            token.kind = TOKEN_GREATER_EQUAL;
        } else {
            token.kind = TOKEN_GREATER;
        }
        break;
    case '(': token.kind = TOKEN_LEFT_PAREN; break;
    case ')': token.kind = TOKEN_RIGHT_PAREN; break;
    case ',': token.kind = TOKEN_COMMA; break;
    case '.':
        if (peek(parser) == '.') {
            advance_char(parser);
            token.kind = TOKEN_RANGE;
        } else {
            token.kind = TOKEN_DOT;
        }
        break;
    case '[': token.kind = TOKEN_LEFT_BRACKET; break;
    case ']': token.kind = TOKEN_RIGHT_BRACKET; break;
    case '{': token.kind = TOKEN_LEFT_BRACE; break;
    case '}': token.kind = TOKEN_RIGHT_BRACE; break;
    case ';': token.kind = TOKEN_SEMICOLON; break;
    case ':': token.kind = TOKEN_COLON; break;
    case '&':
        if (peek(parser) == '&') {
            advance_char(parser);
            token.kind = TOKEN_AND;
        } else {
            report_error(parser, token.line, token.column,
                         MESSAGE_UNEXPECTED_CHARACTER);
            token.kind = TOKEN_INVALID;
        }
        break;
    case '|':
        if (peek(parser) == '|') {
            advance_char(parser);
            token.kind = TOKEN_OR;
        } else {
            report_error(parser, token.line, token.column,
                         MESSAGE_UNEXPECTED_CHARACTER);
            token.kind = TOKEN_INVALID;
        }
        break;
    default:
        report_error(parser, token.line, token.column,
                     MESSAGE_UNEXPECTED_CHARACTER);
        token.kind = TOKEN_INVALID;
        break;
    }
    return token;
}

void advance_token(Parser *parser)
{
    if (!parser->failed) {
        parser->current = scan_token(parser);
    }
}

static unsigned long long prng_state = 0;
static int prng_initialized = 0;

void set_prng_seed(unsigned long long seed)
{
    if (seed == 0) {
        seed = 0x853c49e6748fea9bULL;
    }
    prng_state = seed;
    prng_initialized = 1;
}

static void ensure_prng_initialized(void)
{
    if (!prng_initialized) {
        unsigned long long t = (unsigned long long)time(NULL);
        set_prng_seed((t ^ 0x5a17e29b9ULL) + 0xda942042e4dd58b5ULL);
    }
}

double next_random_double(void)
{
    ensure_prng_initialized();
    prng_state ^= prng_state << 13;
    prng_state ^= prng_state >> 7;
    prng_state ^= prng_state << 17;
    return (double)(prng_state >> 11) * (1.0 / 9007199254740992.0);
}

Value number_value(double number)
{
    Value value;
    value.kind = VALUE_NUMBER;
    value.number = number;
    value.string_offset = 0;
    value.string_length = 0;
    value.owned_string = NULL;
    value.string_source = NULL;
    value.list = NULL;
    return value;
}

Variable *find_variable(Parser *parser, Token name)
{
    Environment *environment;
    for (environment = parser->environment; environment != NULL;
         environment = environment->parent) {
        size_t index;
        for (index = 0; index < environment->variable_count; index++) {
            Variable *variable = &environment->variables[index];
            if (variable->name_length == name.string_length &&
                memcmp(variable->name,
                       parser->source + name.string_offset,
                       name.string_length) == 0) {
                return variable;
            }
        }
    }
    return NULL;
}

int declare_variable_ex(Parser *parser, Token name, Value value, int is_constant)
{
    Environment *environment = parser->environment;
    Variable *variables;
    char *variable_name;
    size_t capacity;
    if (environment->variable_count == environment->variable_capacity) {
        if (environment->variable_capacity == 0) {
            capacity = 8;
        } else {
            if (environment->variable_capacity >
                (size_t)-1 / 2 / sizeof(*environment->variables)) {
                report_error(parser, name.line, name.column,
                             MESSAGE_OUT_OF_MEMORY_FOR_VARIABLE);
                return 0;
            }
            capacity = environment->variable_capacity * 2;
        }
        variables = (Variable *)realloc(environment->variables,
                                        capacity * sizeof(*variables));
        if (variables == NULL) {
            report_error(parser, name.line, name.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_VARIABLE);
            return 0;
        }
        environment->variables = variables;
        environment->variable_capacity = capacity;
    }

    variable_name = (char *)malloc(name.string_length + 1);
    if (variable_name == NULL) {
        report_error(parser, name.line, name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_VARIABLE);
        return 0;
    }
    memcpy(variable_name, parser->source + name.string_offset,
           name.string_length);
    variable_name[name.string_length] = '\0';
    environment->variables[environment->variable_count].name = variable_name;
    environment->variables[environment->variable_count].name_length =
        name.string_length;
    environment->variables[environment->variable_count].value = value;
    environment->variables[environment->variable_count].is_constant = is_constant;
    environment->variable_count++;
    return 1;
}

int declare_variable(Parser *parser, Token name, Value value)
{
    return declare_variable_ex(parser, name, value, 0);
}

int assign_variable(Parser *parser, Token name, Value value)
{
    Variable *variable = find_variable(parser, name);
    if (variable == NULL) {
        report_error(parser, name.line, name.column,
                     MESSAGE_UNDEFINED_VARIABLE);
        return 0;
    }
    if (variable->is_constant) {
        report_error(parser, name.line, name.column,
                     MESSAGE_CANNOT_REASSIGN_CONSTANT);
        return 0;
    }
    variable->value = value;
    return 1;
}











Value null_value(void)
{
    Value value = number_value(0.0);
    value.kind = VALUE_NULL;
    return value;
}

Function *find_function(Parser *parser, Token name)
{
    size_t index;
    for (index = 0; index < parser->function_table->count; index++) {
        Function *function = &parser->function_table->items[index];
        if (function->name_length == name.string_length &&
            memcmp(function->name,
                   parser->source + name.string_offset,
                   name.string_length) == 0) {
            return function;
        }
    }
    return NULL;
}

static Function *find_function_by_name(Parser *parser, const char *name, size_t length)
{
    size_t index;
    for (index = 0; index < parser->function_table->count; index++) {
        Function *function = &parser->function_table->items[index];
        if (function->name_length == length &&
            memcmp(function->name, name, length) == 0) {
            return function;
        }
    }
    return NULL;
}

Class *find_class(Parser *parser, Token name)
{
    if (parser->class_table == NULL) return NULL;
    for (size_t i = 0; i < parser->class_table->count; i++) {
        Class *cls = &parser->class_table->items[i];
        if (cls->name_length == name.string_length &&
            memcmp(cls->name, parser->source + name.string_offset, name.string_length) == 0) {
            return cls;
        }
    }
    return NULL;
}

Class *find_class_by_name(Parser *parser, const char *name, size_t length)
{
    if (parser->class_table == NULL) return NULL;
    for (size_t i = 0; i < parser->class_table->count; i++) {
        Class *cls = &parser->class_table->items[i];
        if (cls->name_length == length &&
            memcmp(cls->name, name, length) == 0) {
            return cls;
        }
    }
    return NULL;
}

Function *find_class_method(Parser *parser, Class *cls, Token method_name)
{
    while (cls != NULL) {
        for (size_t i = 0; i < cls->methods.count; i++) {
            Function *fn = &cls->methods.items[i];
            if (fn->name_length == method_name.string_length &&
                memcmp(fn->name, parser->source + method_name.string_offset, method_name.string_length) == 0) {
                return fn;
            }
        }
        if (cls->parent_name != NULL) {
            cls = find_class_by_name(parser, cls->parent_name, cls->parent_length);
        } else {
            cls = NULL;
        }
    }
    return NULL;
}

Function *find_class_constructor(Parser *parser, Class *cls)
{
    while (cls != NULL) {
        if (cls->constructor != NULL) {
            return cls->constructor;
        }
        if (cls->parent_name != NULL) {
            cls = find_class_by_name(parser, cls->parent_name, cls->parent_length);
        } else {
            cls = NULL;
        }
    }
    return NULL;
}

int declare_variable_raw(Parser *parser, const char *name, size_t name_length, Value value)
{
    Environment *environment = parser->environment;
    Variable *variables;
    char *variable_name;
    size_t capacity;

    if (environment->variable_count == environment->variable_capacity) {
        if (environment->variable_capacity == 0) {
            capacity = 8;
        } else {
            capacity = environment->variable_capacity * 2;
        }
        variables = (Variable *)realloc(environment->variables,
                                        capacity * sizeof(*variables));
        if (variables == NULL) {
            return 0;
        }
        environment->variables = variables;
        environment->variable_capacity = capacity;
    }

    variable_name = (char *)malloc(name_length + 1);
    if (variable_name == NULL) {
        return 0;
    }
    memcpy(variable_name, name, name_length);
    variable_name[name_length] = '\0';
    environment->variables[environment->variable_count].name = variable_name;
    environment->variables[environment->variable_count].name_length = name_length;
    environment->variables[environment->variable_count].value = value;
    environment->variables[environment->variable_count].is_constant = 0;
    environment->variable_count++;
    return 1;
}

int token_matches(Parser *parser, Token token, const char *text)
{
    size_t length = strlen(text);
    return token.string_length == length &&
           memcmp(parser->source + token.string_offset, text, length) == 0;
}

static int is_builtin_v1(Parser *parser, Token name)
{
    if (token_matches(parser, name, "વાંચો")) return 1;
    if (token_matches(parser, name, "vancho")) return 1;
    if (token_matches(parser, name, "લંબાઈ")) return 1;
    if (token_matches(parser, name, "lambai")) return 1;
    if (token_matches(parser, name, "સંખ્યા")) return 1;
    if (token_matches(parser, name, "sankhya")) return 1;
    if (token_matches(parser, name, "લખાણ")) return 1;
    if (token_matches(parser, name, "lakhan")) return 1;
    if (token_matches(parser, name, "પ્રકાર")) return 1;
    if (token_matches(parser, name, "prakar")) return 1;
    if (token_matches(parser, name, "ઉમેરો")) return 1;
    if (token_matches(parser, name, "umero")) return 1;
    if (token_matches(parser, name, "કાપો")) return 1;
    if (token_matches(parser, name, "kapo")) return 1;
    if (token_matches(parser, name, "શોધો")) return 1;
    if (token_matches(parser, name, "shodho")) return 1;
    if (token_matches(parser, name, "કાઢો")) return 1;
    if (token_matches(parser, name, "kadho")) return 1;
    if (token_matches(parser, name, "પહેલી_એબીસીડી")) return 1;
    if (token_matches(parser, name, "peli_abcd")) return 1;
    if (token_matches(parser, name, "બીજી_એબીસીડી")) return 1;
    if (token_matches(parser, name, "biji_abcd")) return 1;
    if (token_matches(parser, name, "મહત્તમ")) return 1;
    if (token_matches(parser, name, "mahatam")) return 1;
    if (token_matches(parser, name, "ન્યૂનતમ")) return 1;
    if (token_matches(parser, name, "nyunatam")) return 1;
    if (token_matches(parser, name, "ધન_મૂલ્ય")) return 1;
    if (token_matches(parser, name, "dhan_mulya")) return 1;
    if (token_matches(parser, name, "ઉલટાવો")) return 1;
    if (token_matches(parser, name, "ultavo")) return 1;
    if (token_matches(parser, name, "ભાગ")) return 1;
    if (token_matches(parser, name, "bhag")) return 1;
    if (token_matches(parser, name, "જોડો")) return 1;
    if (token_matches(parser, name, "jodo")) return 1;
    if (token_matches(parser, name, "સાફ")) return 1;
    if (token_matches(parser, name, "saf")) return 1;
    if (token_matches(parser, name, "ઘાત")) return 1;
    if (token_matches(parser, name, "ghat")) return 1;
    if (token_matches(parser, name, "મૂળ")) return 1;
    if (token_matches(parser, name, "mul")) return 1;
    if (token_matches(parser, name, "ગોઠવો")) return 1;
    if (token_matches(parser, name, "gothvo")) return 1;
    if (token_matches(parser, name, "બદલો")) return 1;
    if (token_matches(parser, name, "badlo")) return 1;
    if (token_matches(parser, name, "શરૂઆત_સાથે")) return 1;
    if (token_matches(parser, name, "sharuat_sathe")) return 1;
    if (token_matches(parser, name, "અંત_સાથે")) return 1;
    if (token_matches(parser, name, "ant_sathe")) return 1;
    if (token_matches(parser, name, "સમાવે_છે")) return 1;
    if (token_matches(parser, name, "samave_chhe")) return 1;
    if (token_matches(parser, name, "ગોળ")) return 1;
    if (token_matches(parser, name, "gol")) return 1;
    if (token_matches(parser, name, "નીચે")) return 1;
    if (token_matches(parser, name, "niche")) return 1;
    if (token_matches(parser, name, "ઉપર")) return 1;
    if (token_matches(parser, name, "upar")) return 1;
    if (token_matches(parser, name, "પુનરાવર્તન")) return 1;
    if (token_matches(parser, name, "punravartan")) return 1;
    if (token_matches(parser, name, "ટુકડો")) return 1;
    if (token_matches(parser, name, "tukdo")) return 1;
    if (token_matches(parser, name, "સ્થાન")) return 1;
    if (token_matches(parser, name, "sthan")) return 1;
    if (token_matches(parser, name, "મૂકો")) return 1;
    if (token_matches(parser, name, "muko")) return 1;
    if (token_matches(parser, name, "ડાબે_ભરો")) return 1;
    if (token_matches(parser, name, "dabe_bharo")) return 1;
    if (token_matches(parser, name, "જમણે_ભરો")) return 1;
    if (token_matches(parser, name, "jamne_bharo")) return 1;
    if (token_matches(parser, name, "સીમા")) return 1;
    if (token_matches(parser, name, "sima")) return 1;
    if (token_matches(parser, name, "યાદચ્છિક")) return 1;
    if (token_matches(parser, name, "yadachhik")) return 1;
    if (token_matches(parser, name, "બીજ")) return 1;
    if (token_matches(parser, name, "beej")) return 1;
    if (token_matches(parser, name, "વિસ્તારો")) return 1;
    if (token_matches(parser, name, "vistaro")) return 1;
    if (token_matches(parser, name, "પાઈ")) return 1;
    if (token_matches(parser, name, "pi")) return 1;
    if (token_matches(parser, name, "ઈ")) return 1;
    if (token_matches(parser, name, "e")) return 1;
    if (token_matches(parser, name, "ચિહ્ન")) return 1;
    if (token_matches(parser, name, "chihna")) return 1;
    if (token_matches(parser, name, "લઘુગણક")) return 1;
    if (token_matches(parser, name, "laghuganak")) return 1;
    if (token_matches(parser, name, "અક્ષર_કોડ")) return 1;
    if (token_matches(parser, name, "akshar_kod")) return 1;
    if (token_matches(parser, name, "કોડ_થી_અક્ષર")) return 1;
    if (token_matches(parser, name, "kod_thi_akshar")) return 1;
    if (token_matches(parser, name, "યાદી_ભરો")) return 1;
    if (token_matches(parser, name, "yadi_bharo")) return 1;
    if (token_matches(parser, name, "સરવાળો_યાદી")) return 1;
    if (token_matches(parser, name, "sarvalo_yadi")) return 1;
    if (token_matches(parser, name, "યાદી_ન્યૂનતમ")) return 1;
    if (token_matches(parser, name, "yadi_nyunatam")) return 1;
    if (token_matches(parser, name, "યાદી_મહત્તમ")) return 1;
    if (token_matches(parser, name, "yadi_mahatam")) return 1;
    if (token_matches(parser, name, "ગણતરી")) return 1;
    if (token_matches(parser, name, "ganatari")) return 1;
    if (token_matches(parser, name, "ગણતરી_વસ્તુ")) return 1;
    if (token_matches(parser, name, "ganatari_vastu")) return 1;
    if (token_matches(parser, name, "ડાબે_કાપો")) return 1;
    if (token_matches(parser, name, "dabe_kapo")) return 1;
    if (token_matches(parser, name, "ડાબે_સાફ")) return 1;
    if (token_matches(parser, name, "dabe_saf")) return 1;
    if (token_matches(parser, name, "જમણે_કાપો")) return 1;
    if (token_matches(parser, name, "jamne_kapo")) return 1;
    if (token_matches(parser, name, "જમણે_સાફ")) return 1;
    if (token_matches(parser, name, "jamne_saf")) return 1;
    if (token_matches(parser, name, "વિભાજન_પંક્તિ")) return 1;
    if (token_matches(parser, name, "vibhaajan_pankti")) return 1;
    if (token_matches(parser, name, "પંક્તિઓ")) return 1;
    if (token_matches(parser, name, "panktiyo")) return 1;
    if (token_matches(parser, name, "પંક્તિ_ભાગ")) return 1;
    if (token_matches(parser, name, "pankti_bhag")) return 1;
    if (token_matches(parser, name, "અક્ષરો")) return 1;
    if (token_matches(parser, name, "aksharo")) return 1;
    if (token_matches(parser, name, "પર્યાવરણ")) return 1;
    if (token_matches(parser, name, "paryavaran")) return 1;
    if (token_matches(parser, name, "બહાર")) return 1;
    if (token_matches(parser, name, "bahar")) return 1;
    if (token_matches(parser, name, "ચકાસો")) return 1;
    if (token_matches(parser, name, "chakaso")) return 1;
    if (token_matches(parser, name, "સમાવે_લખાણ")) return 1;
    if (token_matches(parser, name, "samave_lakhan")) return 1;
    if (token_matches(parser, name, "ફાઇલ_વાંચો")) return 1;
    if (token_matches(parser, name, "file_vancho")) return 1;
    if (token_matches(parser, name, "ફાઇલ_લખો")) return 1;
    if (token_matches(parser, name, "file_lakho")) return 1;
    if (token_matches(parser, name, "ફાઇલ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "file_umero")) return 1;
    if (token_matches(parser, name, "ફાઇલ_છે")) return 1;
    if (token_matches(parser, name, "file_chhe")) return 1;
    if (token_matches(parser, name, "ફાઇલ_કાઢો")) return 1;
    if (token_matches(parser, name, "file_kadho")) return 1;
    if (token_matches(parser, name, "ફાઇલ_હટાવો")) return 1;
    if (token_matches(parser, name, "file_hatao")) return 1;
    if (token_matches(parser, name, "ફાઇલ_કદ")) return 1;
    if (token_matches(parser, name, "file_kad")) return 1;
    if (token_matches(parser, name, "શબ્દકોશ")) return 1;
    if (token_matches(parser, name, "shabdakosh")) return 1;
    if (token_matches(parser, name, "કોશ")) return 1;
    if (token_matches(parser, name, "kosh")) return 1;
    if (token_matches(parser, name, "ચાવીઓ")) return 1;
    if (token_matches(parser, name, "chavio")) return 1;
    if (token_matches(parser, name, "ચાવી")) return 1;
    if (token_matches(parser, name, "chavi")) return 1;
    if (token_matches(parser, name, "મૂલ્યો")) return 1;
    if (token_matches(parser, name, "mulyo")) return 1;
    if (token_matches(parser, name, "દૂર_કરો")) return 1;
    if (token_matches(parser, name, "dur_karo")) return 1;
    if (token_matches(parser, name, "કોશ_દૂર")) return 1;
    if (token_matches(parser, name, "kosh_dur")) return 1;
    if (token_matches(parser, name, "સમય")) return 1;
    if (token_matches(parser, name, "samay")) return 1;
    if (token_matches(parser, name, "તારીખ")) return 1;
    if (token_matches(parser, name, "tarikh")) return 1;
    if (token_matches(parser, name, "વર્ષ")) return 1;
    if (token_matches(parser, name, "varsh")) return 1;
    if (token_matches(parser, name, "મહિનો")) return 1;
    if (token_matches(parser, name, "mahino")) return 1;
    if (token_matches(parser, name, "દિવસ")) return 1;
    if (token_matches(parser, name, "divas")) return 1;
    if (token_matches(parser, name, "કલાક")) return 1;
    if (token_matches(parser, name, "kalak")) return 1;
    if (token_matches(parser, name, "મિનિટ")) return 1;
    if (token_matches(parser, name, "minute")) return 1;
    if (token_matches(parser, name, "સેકન્ડ")) return 1;
    if (token_matches(parser, name, "second")) return 1;
    if (token_matches(parser, name, "શાંત")) return 1;
    if (token_matches(parser, name, "shant")) return 1;
    if (token_matches(parser, name, "રાહ_જુઓ")) return 1;
    if (token_matches(parser, name, "raah_juo")) return 1;
    if (token_matches(parser, name, "ફેંકો")) return 1;
    if (token_matches(parser, name, "phenko")) return 1;
    if (token_matches(parser, name, "જેસન_વાંચો")) return 1;
    if (token_matches(parser, name, "json_vancho")) return 1;
    if (token_matches(parser, name, "જેસન_લખો")) return 1;
    if (token_matches(parser, name, "json_lakho")) return 1;
    if (token_matches(parser, name, "દલીલો")) return 1;
    if (token_matches(parser, name, "daleelo")) return 1;
    if (token_matches(parser, name, "દલીલ_યાદી")) return 1;
    if (token_matches(parser, name, "arg_yadi")) return 1;
    if (token_matches(parser, name, "દ્વિ_સંખ્યા")) return 1;
    if (token_matches(parser, name, "dvi_sankhya")) return 1;
    if (token_matches(parser, name, "દ્વિ_થી_સંખ્યા")) return 1;
    if (token_matches(parser, name, "dvi_thi_sankhya")) return 1;
    if (token_matches(parser, name, "હેક્સ_લખાણ")) return 1;
    if (token_matches(parser, name, "hex_lakhan")) return 1;
    if (token_matches(parser, name, "હેક્સ_થી_સંખ્યા")) return 1;
    if (token_matches(parser, name, "hex_thi_sankhya")) return 1;
    if (token_matches(parser, name, "ફોલ્ડર_છે")) return 1;
    if (token_matches(parser, name, "folder_chhe")) return 1;
    if (token_matches(parser, name, "ફોલ્ડર_બનાવો")) return 1;
    if (token_matches(parser, name, "folder_banao")) return 1;
    if (token_matches(parser, name, "ફોલ્ડર_સૂચિ")) return 1;
    if (token_matches(parser, name, "folder_suchi")) return 1;
    if (token_matches(parser, name, "કમાન્ડ_ચલાવો")) return 1;
    if (token_matches(parser, name, "command_chalao")) return 1;
    if (token_matches(parser, name, "સિસ્ટમ")) return 1;
    if (token_matches(parser, name, "system_kary")) return 1;
    if (token_matches(parser, name, "નકશો_યાદી")) return 1;
    if (token_matches(parser, name, "naksho_yadi")) return 1;
    if (token_matches(parser, name, "ગાળો_યાદી")) return 1;
    if (token_matches(parser, name, "gaalo_yadi")) return 1;
    if (token_matches(parser, name, "સમેટો_યાદી")) return 1;
    if (token_matches(parser, name, "sameto_yadi")) return 1;
    if (token_matches(parser, name, "શોધો_યાદી")) return 1;
    if (token_matches(parser, name, "shodho_yadi")) return 1;
    if (token_matches(parser, name, "શોધો_સૂચક_યાદી")) return 1;
    if (token_matches(parser, name, "shodho_suchak_yadi")) return 1;
    if (token_matches(parser, name, "ચપટી_યાદી")) return 1;
    if (token_matches(parser, name, "chapti_yadi")) return 1;
    if (token_matches(parser, name, "ઝીપ_યાદી")) return 1;
    if (token_matches(parser, name, "zip_yadi")) return 1;
    if (token_matches(parser, name, "પેટર્ન_શોધો")) return 1;
    if (token_matches(parser, name, "pattern_shodho")) return 1;
    if (token_matches(parser, name, "લખાણ_બદલો_દરેક")) return 1;
    if (token_matches(parser, name, "lakhan_badlo_darek")) return 1;
    if (token_matches(parser, name, "બેઝ૬૪_કોડ")) return 1;
    if (token_matches(parser, name, "base64_kod")) return 1;
    if (token_matches(parser, name, "બેઝ૬૪_ડીકોડ")) return 1;
    if (token_matches(parser, name, "base64_decode")) return 1;
    if (token_matches(parser, name, "શીર્ષક_લખાણ")) return 1;
    if (token_matches(parser, name, "shirshak_lakhan")) return 1;
    if (token_matches(parser, name, "પ્રથમ_મોટી")) return 1;
    if (token_matches(parser, name, "pratham_moti")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ")) return 1;
    if (token_matches(parser, name, "swaroop")) return 1;
    if (token_matches(parser, name, "લખાણ_અંતર")) return 1;
    if (token_matches(parser, name, "lakhan_antar")) return 1;
    if (token_matches(parser, name, "શા૨૫૬_હેશ")) return 1;
    if (token_matches(parser, name, "sha256_hash")) return 1;
    if (token_matches(parser, name, "સાઇન")) return 1;
    if (token_matches(parser, name, "sine")) return 1;
    if (token_matches(parser, name, "કોસાઇન")) return 1;
    if (token_matches(parser, name, "cosine")) return 1;
    if (token_matches(parser, name, "ટેન્જન્ટ")) return 1;
    if (token_matches(parser, name, "tangent")) return 1;
    if (token_matches(parser, name, "આર્કસાઇન")) return 1;
    if (token_matches(parser, name, "arcsin")) return 1;
    if (token_matches(parser, name, "આર્કકોસ")) return 1;
    if (token_matches(parser, name, "arccos")) return 1;
    if (token_matches(parser, name, "આર્કટેન")) return 1;
    if (token_matches(parser, name, "arctan")) return 1;
    if (token_matches(parser, name, "ગુરુ_તમ")) return 1;
    if (token_matches(parser, name, "guru_tam")) return 1;
    if (token_matches(parser, name, "લઘુ_તમ")) return 1;
    if (token_matches(parser, name, "laghu_tam")) return 1;
    if (token_matches(parser, name, "અંશ_થી_રેડિયન")) return 1;
    if (token_matches(parser, name, "ansha_thi_radian")) return 1;
    if (token_matches(parser, name, "રેડિયન_થી_અંશ")) return 1;
    if (token_matches(parser, name, "radian_thi_ansha")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_સરવાળો")) return 1;
    if (token_matches(parser, name, "matrix_sarvalo")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "matrix_gunakar")) return 1;
    if (token_matches(parser, name, "ભાષા_આવૃત્તિ")) return 1;
    if (token_matches(parser, name, "bhasha_avrutti")) return 1;
    if (token_matches(parser, name, "પ્લેટફોર્મ_નામ")) return 1;
    if (token_matches(parser, name, "platform_nam")) return 1;
    if (token_matches(parser, name, "પર્યાવરણ")) return 1;
    if (token_matches(parser, name, "paryavaran")) return 1;
    if (token_matches(parser, name, "પર્યાવરણ_લખો")) return 1;
    if (token_matches(parser, name, "paryavaran_lakho")) return 1;
    if (token_matches(parser, name, "પાથ_જોડો")) return 1;
    if (token_matches(parser, name, "path_jodo")) return 1;
    if (token_matches(parser, name, "પાથ_વિસ્તરણ")) return 1;
    if (token_matches(parser, name, "path_vistaran")) return 1;
    if (token_matches(parser, name, "પાથ_મુખ્ય")) return 1;
    if (token_matches(parser, name, "path_mukhya")) return 1;
    if (token_matches(parser, name, "પાથ_ફોલ્ડર")) return 1;
    if (token_matches(parser, name, "path_folder")) return 1;
    if (token_matches(parser, name, "યુયુઆઈડી_બનાવો")) return 1;
    if (token_matches(parser, name, "uuid_banao")) return 1;
    if (token_matches(parser, name, "યુઆરએલ_કોડ")) return 1;
    if (token_matches(parser, name, "url_kod")) return 1;
    if (token_matches(parser, name, "યુઆરએલ_ડીકોડ")) return 1;
    if (token_matches(parser, name, "url_decode")) return 1;
    if (token_matches(parser, name, "યાદી_સરવાળો")) return 1;
    if (token_matches(parser, name, "yadi_sarvalo")) return 1;
    if (token_matches(parser, name, "યાદી_સરેરાશ")) return 1;
    if (token_matches(parser, name, "yadi_sareras")) return 1;
    if (token_matches(parser, name, "યાદી_મધ્યસ્થ")) return 1;
    if (token_matches(parser, name, "yadi_madhyastha")) return 1;
    if (token_matches(parser, name, "લેખન_પૂર્ણ_ડાબી")) return 1;
    if (token_matches(parser, name, "lakhan_purn_dabi")) return 1;
    if (token_matches(parser, name, "લેખન_પૂર્ણ_જમણી")) return 1;
    if (token_matches(parser, name, "lakhan_purn_jamni")) return 1;
    if (token_matches(parser, name, "બીટ_અને")) return 1;
    if (token_matches(parser, name, "bit_ane")) return 1;
    if (token_matches(parser, name, "બીટ_અથવા")) return 1;
    if (token_matches(parser, name, "bit_athva")) return 1;
    if (token_matches(parser, name, "બીટ_એક્સઓર")) return 1;
    if (token_matches(parser, name, "bit_xor")) return 1;
    if (token_matches(parser, name, "બીટ_નહિ")) return 1;
    if (token_matches(parser, name, "bit_nahi")) return 1;
    if (token_matches(parser, name, "બીટ_શિફ્ટ_ડાબી")) return 1;
    if (token_matches(parser, name, "bit_shifte_dabi")) return 1;
    if (token_matches(parser, name, "બીટ_શિફ્ટ_જમણી")) return 1;
    if (token_matches(parser, name, "bit_shifte_jamni")) return 1;
    if (token_matches(parser, name, "યાદી_અનન્ય")) return 1;
    if (token_matches(parser, name, "yadi_ananya")) return 1;
    if (token_matches(parser, name, "યાદી_મેળ")) return 1;
    if (token_matches(parser, name, "yadi_mel")) return 1;
    if (token_matches(parser, name, "યાદી_છેદ")) return 1;
    if (token_matches(parser, name, "yadi_chhed")) return 1;
    if (token_matches(parser, name, "યાદી_તફાવત")) return 1;
    if (token_matches(parser, name, "yadi_tavat")) return 1;
    if (token_matches(parser, name, "અક્ષર_કોડ")) return 1;
    if (token_matches(parser, name, "akshar_kod")) return 1;
    if (token_matches(parser, name, "કોડ_થી_અક્ષર")) return 1;
    if (token_matches(parser, name, "kod_thi_akshar")) return 1;
    if (token_matches(parser, name, "લૉગ_કુદરતી")) return 1;
    if (token_matches(parser, name, "log_kudrati")) return 1;
    if (token_matches(parser, name, "લૉગ_૧૦")) return 1;
    if (token_matches(parser, name, "log_10")) return 1;
    if (token_matches(parser, name, "ઘાત_મૂળ")) return 1;
    if (token_matches(parser, name, "ghat_mul")) return 1;
    if (token_matches(parser, name, "ઈ_ઘાત")) return 1;
    if (token_matches(parser, name, "e_ghat")) return 1;
    if (token_matches(parser, name, "યાદી_ઊલટે_ક્રમ")) return 1;
    if (token_matches(parser, name, "yadi_ulte_kram")) return 1;
    if (token_matches(parser, name, "યાદી_ટુકડા")) return 1;
    if (token_matches(parser, name, "yadi_tukda")) return 1;
    if (token_matches(parser, name, "યાદી_ખીચડી")) return 1;
    if (token_matches(parser, name, "yadi_khichdi")) return 1;
    if (token_matches(parser, name, "ચાવી_છે")) return 1;
    if (token_matches(parser, name, "chavi_chhe")) return 1;
    if (token_matches(parser, name, "કોશ_જોડો")) return 1;
    if (token_matches(parser, name, "kosh_jodo")) return 1;
    if (token_matches(parser, name, "માઇક્રો_સમય")) return 1;
    if (token_matches(parser, name, "micro_samay")) return 1;
    if (token_matches(parser, name, "લેખન_આવૃત્તિ")) return 1;
    if (token_matches(parser, name, "lakhan_aavrutti")) return 1;
    if (token_matches(parser, name, "લેખન_ગણતરી")) return 1;
    if (token_matches(parser, name, "lakhan_ganatari")) return 1;
    if (token_matches(parser, name, "લેખન_ટુકડા_યાદી")) return 1;
    if (token_matches(parser, name, "lakhan_tukda_yadi")) return 1;
    if (token_matches(parser, name, "ફાઇલ_લાઇન_વાંચો")) return 1;
    if (token_matches(parser, name, "file_line_vancho")) return 1;
    if (token_matches(parser, name, "હેક્સ_થી_લેખન")) return 1;
    if (token_matches(parser, name, "hex_thi_lakhan")) return 1;
    if (token_matches(parser, name, "સીએસવી_વાંચો")) return 1;
    if (token_matches(parser, name, "csv_vancho")) return 1;
    if (token_matches(parser, name, "સંખ્યા_છે")) return 1;
    if (token_matches(parser, name, "sankhya_chhe")) return 1;
    if (token_matches(parser, name, "લેખન_છે")) return 1;
    if (token_matches(parser, name, "lakhan_chhe")) return 1;
    if (token_matches(parser, name, "યાદી_છે")) return 1;
    if (token_matches(parser, name, "yadi_chhe")) return 1;
    if (token_matches(parser, name, "કોશ_છે")) return 1;
    if (token_matches(parser, name, "kosh_chhe")) return 1;
    if (token_matches(parser, name, "નકામો_છે")) return 1;
    if (token_matches(parser, name, "nakamo_chhe")) return 1;
    if (token_matches(parser, name, "સુવો")) return 1;
    if (token_matches(parser, name, "suvo")) return 1;
    if (token_matches(parser, name, "વિલંબ")) return 1;
    if (token_matches(parser, name, "vilamb")) return 1;
    if (token_matches(parser, name, "નિકાલ")) return 1;
    if (token_matches(parser, name, "nikal")) return 1;
    if (token_matches(parser, name, "સ્થાનક_ફોલ્ડર")) return 1;
    if (token_matches(parser, name, "sthanak_folder")) return 1;
    if (token_matches(parser, name, "ફોલ્ડર_બદલો")) return 1;
    if (token_matches(parser, name, "folder_badlo")) return 1;
    if (token_matches(parser, name, "સંગ્રહ_લખો")) return 1;
    if (token_matches(parser, name, "sangrah_lakho")) return 1;
    if (token_matches(parser, name, "સંગ્રહ_વાંચો")) return 1;
    if (token_matches(parser, name, "sangrah_vancho")) return 1;
    if (token_matches(parser, name, "ઈની_વાંચો")) return 1;
    if (token_matches(parser, name, "ini_vancho")) return 1;
    if (token_matches(parser, name, "પર્યાવરણ_વિસ્તારણ")) return 1;
    if (token_matches(parser, name, "paryavaran_vistaran")) return 1;
    if (token_matches(parser, name, "એચટીટીપી_મેળવો")) return 1;
    if (token_matches(parser, name, "http_melvo")) return 1;
    if (token_matches(parser, name, "એચટીટીપી_મોકલો")) return 1;
    if (token_matches(parser, name, "http_moklo")) return 1;
    if (token_matches(parser, name, "યુઆરએલ_પ્રશ્નો")) return 1;
    if (token_matches(parser, name, "url_prashno")) return 1;
    if (token_matches(parser, name, "વેક્ટર_બિંદુ")) return 1;
    if (token_matches(parser, name, "vector_bindu")) return 1;
    if (token_matches(parser, name, "વેક્ટર_માન")) return 1;
    if (token_matches(parser, name, "vector_maan")) return 1;
    if (token_matches(parser, name, "કોસાઇન_સમાનતા")) return 1;
    if (token_matches(parser, name, "cosine_samanata")) return 1;
    if (token_matches(parser, name, "અંતર_યુક્લિડિયન")) return 1;
    if (token_matches(parser, name, "antar_euclidean")) return 1;
    if (token_matches(parser, name, "એમએલ_રેખીય_સંબંધ")) return 1;
    if (token_matches(parser, name, "ml_rekhiya_sambandh")) return 1;
    if (token_matches(parser, name, "એમએલ_સિગ્મોઇડ")) return 1;
    if (token_matches(parser, name, "ml_sigmoid")) return 1;
    if (token_matches(parser, name, "એમએલ_રેલુ")) return 1;
    if (token_matches(parser, name, "ml_relu")) return 1;
    if (token_matches(parser, name, "એમએલ_સોફ્ટમેક્સ")) return 1;
    if (token_matches(parser, name, "ml_softmax")) return 1;
    if (token_matches(parser, name, "એમએલ_એમએસઈ")) return 1;
    if (token_matches(parser, name, "ml_mse")) return 1;
    if (token_matches(parser, name, "એમએલ_ન્યૂનતમ_મહત્તમ")) return 1;
    if (token_matches(parser, name, "ml_minmax_scaling")) return 1;
    if (token_matches(parser, name, "એમએલ_કેમીન્સ")) return 1;
    if (token_matches(parser, name, "ml_kmeans")) return 1;
    if (token_matches(parser, name, "શોધો_દ્વિમુખી")) return 1;
    if (token_matches(parser, name, "shodho_dvimukhi")) return 1;
    if (token_matches(parser, name, "શોધો_સરખું")) return 1;
    if (token_matches(parser, name, "shodho_sarshu")) return 1;
    if (token_matches(parser, name, "સંખ્યા_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "sankhya_rupantar")) return 1;
    if (token_matches(parser, name, "લખાણ_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "lakhan_rupantar")) return 1;
    if (token_matches(parser, name, "વેબ_સર્વર")) return 1;
    if (token_matches(parser, name, "web_server")) return 1;
    if (token_matches(parser, name, "વેબ_સર્વર_બંધ")) return 1;
    if (token_matches(parser, name, "web_server_bandh")) return 1;
    if (token_matches(parser, name, "વેબ_ફાઇલ")) return 1;
    if (token_matches(parser, name, "web_static_file")) return 1;
    if (token_matches(parser, name, "url_બનાવો")) return 1;
    if (token_matches(parser, name, "url_banao")) return 1;
    if (token_matches(parser, name, "ડેટાબેઝ_ખોલો")) return 1;
    if (token_matches(parser, name, "db_kholo")) return 1;
    if (token_matches(parser, name, "ડેટાબેઝ_ચલાવો")) return 1;
    if (token_matches(parser, name, "db_chalao")) return 1;
    if (token_matches(parser, name, "ડેટાબેઝ_શોધો")) return 1;
    if (token_matches(parser, name, "db_shodho")) return 1;
    if (token_matches(parser, name, "ડેટાબેઝ_ગણતરી")) return 1;
    if (token_matches(parser, name, "db_count")) return 1;
    if (token_matches(parser, name, "ડેટાબેઝ_બંધ")) return 1;
    if (token_matches(parser, name, "db_bandh")) return 1;
    if (token_matches(parser, name, "સમય_પછી")) return 1;
    if (token_matches(parser, name, "samay_pachhi")) return 1;
    if (token_matches(parser, name, "સમય_અંતરે")) return 1;
    if (token_matches(parser, name, "samay_antare")) return 1;
    if (token_matches(parser, name, "અસિંક_ચલાવો")) return 1;
    if (token_matches(parser, name, "async_chalao")) return 1;
    if (token_matches(parser, name, "અસિંક_પરિણામ")) return 1;
    if (token_matches(parser, name, "async_parinam")) return 1;
    if (token_matches(parser, name, "થ્રેડ_આઈડી")) return 1;
    if (token_matches(parser, name, "thread_id")) return 1;
    if (token_matches(parser, name, "એનએલપી_ગુજરાતી_ટોકન")) return 1;
    if (token_matches(parser, name, "nlp_gujarati_token")) return 1;
    if (token_matches(parser, name, "એનએલપી_માત્રા_કાઢો")) return 1;
    if (token_matches(parser, name, "nlp_matra_kadho")) return 1;
    if (token_matches(parser, name, "એનએલપી_શબ્દ_આવૃત્તિ")) return 1;
    if (token_matches(parser, name, "nlp_shabda_aavrutti")) return 1;
    if (token_matches(parser, name, "એમએલ_ટીએફઆઈડીએફ")) return 1;
    if (token_matches(parser, name, "ml_tfidf")) return 1;
    if (token_matches(parser, name, "એમએલ_નાઈવ_બેયસ_તાલીમ")) return 1;
    if (token_matches(parser, name, "ml_naive_bayes_train")) return 1;
    if (token_matches(parser, name, "એમએલ_નાઈવ_બેયસ_અનુમાન")) return 1;
    if (token_matches(parser, name, "ml_naive_bayes_predict")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_ટ્રાન્સપોઝ")) return 1;
    if (token_matches(parser, name, "matrix_transpose")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_નિશ્ચાયક")) return 1;
    if (token_matches(parser, name, "matrix_determinant")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_એકમ")) return 1;
    if (token_matches(parser, name, "matrix_identity")) return 1;
    if (token_matches(parser, name, "ચાર્ટ_સ્તંભ")) return 1;
    if (token_matches(parser, name, "chart_terminal_bar")) return 1;
    if (token_matches(parser, name, "એફએફઆઈ_કૉલ")) return 1;
    if (token_matches(parser, name, "ffi_call")) return 1;
    if (token_matches(parser, name, "વેબસોકેટ_સર્વર")) return 1;
    if (token_matches(parser, name, "websocket_server")) return 1;
    if (token_matches(parser, name, "વેબસોકેટ_મોકલો")) return 1;
    if (token_matches(parser, name, "websocket_moklo")) return 1;
    if (token_matches(parser, name, "વેબસોકેટ_બંધ")) return 1;
    if (token_matches(parser, name, "websocket_bandh")) return 1;
    if (token_matches(parser, name, "વેબસોકેટ_ગ્રાહક")) return 1;
    if (token_matches(parser, name, "websocket_client")) return 1;
    if (token_matches(parser, name, "શા૧_હેશ")) return 1;
    if (token_matches(parser, name, "sha1_hash")) return 1;
    if (token_matches(parser, name, "નમૂનો_રેન્ડર")) return 1;
    if (token_matches(parser, name, "render_template")) return 1;
    if (token_matches(parser, name, "જેડબલ્યુટી_બનાવો")) return 1;
    if (token_matches(parser, name, "jwt_banao")) return 1;
    if (token_matches(parser, name, "જેડબલ્યુટી_તપાસ")) return 1;
    if (token_matches(parser, name, "jwt_tapas")) return 1;
    if (token_matches(parser, name, "એચટીએમએલ_સાફ")) return 1;
    if (token_matches(parser, name, "html_saf")) return 1;
    if (token_matches(parser, name, "ડીએફ_ખોલો")) return 1;
    if (token_matches(parser, name, "df_kholo")) return 1;
    if (token_matches(parser, name, "ડીએફ_ગાળો")) return 1;
    if (token_matches(parser, name, "df_filter")) return 1;
    if (token_matches(parser, name, "ડીએફ_જૂથ")) return 1;
    if (token_matches(parser, name, "df_group_by")) return 1;
    if (token_matches(parser, name, "ડીએફ_વર્ણન")) return 1;
    if (token_matches(parser, name, "df_describe")) return 1;
    if (token_matches(parser, name, "ડીએફ_સીએસવી")) return 1;
    if (token_matches(parser, name, "df_to_csv")) return 1;
    if (token_matches(parser, name, "એનએન_બનાવો")) return 1;
    if (token_matches(parser, name, "nn_create")) return 1;
    if (token_matches(parser, name, "એનએન_આગળ")) return 1;
    if (token_matches(parser, name, "nn_forward")) return 1;
    if (token_matches(parser, name, "એનએન_તાલીમ")) return 1;
    if (token_matches(parser, name, "nn_train")) return 1;
    if (token_matches(parser, name, "ટેનએચ")) return 1;
    if (token_matches(parser, name, "math_tanh")) return 1;
    if (token_matches(parser, name, "લીકી_રેલુ")) return 1;
    if (token_matches(parser, name, "math_leaky_relu")) return 1;
    if (token_matches(parser, name, "આંકડા_સહસંબંધ")) return 1;
    if (token_matches(parser, name, "stat_pearson")) return 1;
    if (token_matches(parser, name, "આંકડા_ઝેડ_સ્કોર")) return 1;
    if (token_matches(parser, name, "stat_zscore")) return 1;
    if (token_matches(parser, name, "ચાર્ટ_બિંદુ")) return 1;
    if (token_matches(parser, name, "chart_terminal_scatter")) return 1;
    if (token_matches(parser, name, "ચાર્ટ_બોક્સ")) return 1;
    if (token_matches(parser, name, "chart_terminal_box")) return 1;
    if (token_matches(parser, name, "ચાર્ટ_આવૃત્તિ_સ્તંભ")) return 1;
    if (token_matches(parser, name, "chart_terminal_histogram")) return 1;
    if (token_matches(parser, name, "ગણિત_ઉકેલો")) return 1;
    if (token_matches(parser, name, "math_eval")) return 1;
    if (token_matches(parser, name, "વિન્ડો_બનાવો")) return 1;
    if (token_matches(parser, name, "gui_window")) return 1;
    if (token_matches(parser, name, "બટન_બનાવો")) return 1;
    if (token_matches(parser, name, "gui_button")) return 1;
    if (token_matches(parser, name, "લખાણ_બનાવો")) return 1;
    if (token_matches(parser, name, "gui_text")) return 1;
    if (token_matches(parser, name, "કેનવાસ_દોરો")) return 1;
    if (token_matches(parser, name, "gui_canvas_draw")) return 1;
    if (token_matches(parser, name, "ઘટના_ચક્ર")) return 1;
    if (token_matches(parser, name, "gui_event_loop")) return 1;
    if (token_matches(parser, name, "પેકેજ_માહિતી")) return 1;
    if (token_matches(parser, name, "pkg_info")) return 1;
    if (token_matches(parser, name, "પેકેજ_લોડ")) return 1;
    if (token_matches(parser, name, "pkg_load")) return 1;
    if (token_matches(parser, name, "વોસમ_કમ્પાઇલ")) return 1;
    if (token_matches(parser, name, "wasm_compile")) return 1;
    if (token_matches(parser, name, "ડોમ_પસંદ")) return 1;
    if (token_matches(parser, name, "dom_select")) return 1;
    if (token_matches(parser, name, "ડોમ_લખાણ")) return 1;
    if (token_matches(parser, name, "dom_set_html")) return 1;
    if (token_matches(parser, name, "ડોમ_શૈલી")) return 1;
    if (token_matches(parser, name, "dom_set_style")) return 1;
    if (token_matches(parser, name, "ડોમ_ઘટના")) return 1;
    if (token_matches(parser, name, "dom_on_event")) return 1;
    if (token_matches(parser, name, "પીજી_જોડો")) return 1;
    if (token_matches(parser, name, "pg_connect")) return 1;
    if (token_matches(parser, name, "પીજી_પ્રશ્ન")) return 1;
    if (token_matches(parser, name, "pg_query")) return 1;
    if (token_matches(parser, name, "માયએસક્યુએલ_જોડો")) return 1;
    if (token_matches(parser, name, "mysql_connect")) return 1;
    if (token_matches(parser, name, "માયએસક્યુએલ_પ્રશ્ન")) return 1;
    if (token_matches(parser, name, "mysql_query")) return 1;
    if (token_matches(parser, name, "વ્યવહાર_શરૂ")) return 1;
    if (token_matches(parser, name, "tx_begin")) return 1;
    if (token_matches(parser, name, "વ્યવહાર_સમાપ્ત")) return 1;
    if (token_matches(parser, name, "tx_commit")) return 1;
    if (token_matches(parser, name, "વ્યવહાર_રદ")) return 1;
    if (token_matches(parser, name, "tx_rollback")) return 1;
    if (token_matches(parser, name, "ડીબી_પૂલ_બનાવો")) return 1;
    if (token_matches(parser, name, "db_pool_create")) return 1;
    if (token_matches(parser, name, "ડીબી_પૂલ_મેળવો")) return 1;
    if (token_matches(parser, name, "db_pool_acquire")) return 1;
    if (token_matches(parser, name, "એસક્યુએલ_તૈયાર")) return 1;
    if (token_matches(parser, name, "sql_prepare")) return 1;
    if (token_matches(parser, name, "ચિત્ર_બનાવો")) return 1;
    if (token_matches(parser, name, "image_create")) return 1;
    if (token_matches(parser, name, "ચિત્ર_બીએમપી_લખો")) return 1;
    if (token_matches(parser, name, "image_write_bmp")) return 1;
    if (token_matches(parser, name, "ચિત્ર_બીએમપી_વાંચો")) return 1;
    if (token_matches(parser, name, "image_read_bmp")) return 1;
    if (token_matches(parser, name, "ચિત્ર_માપ")) return 1;
    if (token_matches(parser, name, "image_resize")) return 1;
    if (token_matches(parser, name, "ચિત્ર_ફિલ્ટર")) return 1;
    if (token_matches(parser, name, "image_filter")) return 1;
    if (token_matches(parser, name, "ચિત્ર_ટર્મિનલ")) return 1;
    if (token_matches(parser, name, "image_terminal")) return 1;
    if (token_matches(parser, name, "અસંકેત_કાર્ય")) return 1;
    if (token_matches(parser, name, "async_task")) return 1;
    if (token_matches(parser, name, "પ્રતીક્ષા")) return 1;
    if (token_matches(parser, name, "async_await")) return 1;
    if (token_matches(parser, name, "અસંકેત_બધા")) return 1;
    if (token_matches(parser, name, "async_all")) return 1;
    if (token_matches(parser, name, "અસંકેત_સુવો")) return 1;
    if (token_matches(parser, name, "async_sleep")) return 1;
    if (token_matches(parser, name, "ઘટના_ઉત્સર્જક")) return 1;
    if (token_matches(parser, name, "event_emitter")) return 1;
    if (token_matches(parser, name, "ચકાસણી_સરખું")) return 1;
    if (token_matches(parser, name, "assert_eq")) return 1;
    if (token_matches(parser, name, "ચકાસણી_સાચું")) return 1;
    if (token_matches(parser, name, "assert_true") || token_matches(parser, name, "assert")) return 1;
    if (token_matches(parser, name, "ચકાસણી_ભૂલ")) return 1;
    if (token_matches(parser, name, "assert_throws")) return 1;
    if (token_matches(parser, name, "બેન્ચ_દોડો")) return 1;
    if (token_matches(parser, name, "bench_run")) return 1;
    if (token_matches(parser, name, "નેટ_મેળવો")) return 1;
    if (token_matches(parser, name, "http_get")) return 1;
    if (token_matches(parser, name, "નેટ_મોકલો")) return 1;
    if (token_matches(parser, name, "http_post")) return 1;
    if (token_matches(parser, name, "સર્વર_બનાવો")) return 1;
    if (token_matches(parser, name, "server_create")) return 1;
    if (token_matches(parser, name, "સર્વર_સાંભળો")) return 1;
    if (token_matches(parser, name, "server_listen")) return 1;
    if (token_matches(parser, name, "સર્વર_બંધ")) return 1;
    if (token_matches(parser, name, "server_close")) return 1;
    if (token_matches(parser, name, "જેસન_વાંચો")) return 1;
    if (token_matches(parser, name, "json_parse")) return 1;
    if (token_matches(parser, name, "જેસન_લખો")) return 1;
    if (token_matches(parser, name, "json_stringify")) return 1;
    if (token_matches(parser, name, "બફર_બનાવો")) return 1;
    if (token_matches(parser, name, "buffer_create")) return 1;
    if (token_matches(parser, name, "બફર_વાંચો")) return 1;
    if (token_matches(parser, name, "buffer_read_u8")) return 1;
    if (token_matches(parser, name, "બફર_લખો")) return 1;
    if (token_matches(parser, name, "buffer_write_bytes")) return 1;
    if (token_matches(parser, name, "હેશ_૨૫૬")) return 1;
    if (token_matches(parser, name, "hash_sha256")) return 1;
    if (token_matches(parser, name, "હેશ_એમડી૫")) return 1;
    if (token_matches(parser, name, "hash_md5")) return 1;
    if (token_matches(parser, name, "એચમેક")) return 1;
    if (token_matches(parser, name, "hmac_sha256")) return 1;
    if (token_matches(parser, name, "બેઝ૬૪_એન્કોડ")) return 1;
    if (token_matches(parser, name, "base64_encode")) return 1;
    if (token_matches(parser, name, "બેઝ૬૪_ડીકોડ")) return 1;
    if (token_matches(parser, name, "base64_decode")) return 1;
    if (token_matches(parser, name, "યાદચ્છિક_આઈડી")) return 1;
    if (token_matches(parser, name, "crypto_uuid")) return 1;
    if (token_matches(parser, name, "તાંતણો_શરૂ")) return 1;
    if (token_matches(parser, name, "thread_spawn")) return 1;
    if (token_matches(parser, name, "તાંતણો_જોડો")) return 1;
    if (token_matches(parser, name, "thread_join")) return 1;
    if (token_matches(parser, name, "મ્યુટેક્સ_બનાવો")) return 1;
    if (token_matches(parser, name, "mutex_create")) return 1;
    if (token_matches(parser, name, "મ્યુટેક્સ_તાળું")) return 1;
    if (token_matches(parser, name, "mutex_lock")) return 1;
    if (token_matches(parser, name, "મ્યુટેક્સ_ખોલો")) return 1;
    if (token_matches(parser, name, "mutex_unlock")) return 1;
    if (token_matches(parser, name, "તાંતણા_પૂલ")) return 1;
    if (token_matches(parser, name, "thread_pool")) return 1;
    if (token_matches(parser, name, "પર્યાવરણ_મેળવો")) return 1;
    if (token_matches(parser, name, "env_get")) return 1;
    if (token_matches(parser, name, "પર્યાવરણ_ગોઠવો")) return 1;
    if (token_matches(parser, name, "env_set")) return 1;
    if (token_matches(parser, name, "પ્રક્રિયા_ચલાવો")) return 1;
    if (token_matches(parser, name, "process_run")) return 1;
    if (token_matches(parser, name, "આદેશ_દલીલો")) return 1;
    if (token_matches(parser, name, "process_args")) return 1;
    if (token_matches(parser, name, "સિગ્નલ_પકડો")) return 1;
    if (token_matches(parser, name, "signal_trap")) return 1;
    if (token_matches(parser, name, "બંડલ_માહિતી")) return 1;
    if (token_matches(parser, name, "bundle_info")) return 1;
    if (token_matches(parser, name, "આઈપીસી_પાઇપ_બનાવો")) return 1;
    if (token_matches(parser, name, "ipc_pipe_create")) return 1;
    if (token_matches(parser, name, "આઈપીસી_પાઇપ_જોડો")) return 1;
    if (token_matches(parser, name, "ipc_pipe_connect")) return 1;
    if (token_matches(parser, name, "આઈપીસી_પાઇપ_લખો")) return 1;
    if (token_matches(parser, name, "ipc_pipe_write")) return 1;
    if (token_matches(parser, name, "આઈપીસી_પાઇપ_વાંચો")) return 1;
    if (token_matches(parser, name, "ipc_pipe_read")) return 1;
    if (token_matches(parser, name, "આઈપીસી_પાઇપ_બંધ")) return 1;
    if (token_matches(parser, name, "ipc_pipe_close")) return 1;
    if (token_matches(parser, name, "રાઉટર_બનાવો")) return 1;
    if (token_matches(parser, name, "router_create")) return 1;
    if (token_matches(parser, name, "રાઉટર_મેળવો")) return 1;
    if (token_matches(parser, name, "router_get")) return 1;
    if (token_matches(parser, name, "રાઉટર_મોકલો")) return 1;
    if (token_matches(parser, name, "router_post")) return 1;
    if (token_matches(parser, name, "રાઉટર_વાપરો")) return 1;
    if (token_matches(parser, name, "router_use")) return 1;
    if (token_matches(parser, name, "રાઉટર_મેળ")) return 1;
    if (token_matches(parser, name, "router_match")) return 1;
    if (token_matches(parser, name, "પ્રોફાઇલ_શરૂ")) return 1;
    if (token_matches(parser, name, "profile_cpu_start")) return 1;
    if (token_matches(parser, name, "પ્રોફાઇલ_બંધ")) return 1;
    if (token_matches(parser, name, "profile_cpu_stop")) return 1;
    if (token_matches(parser, name, "સીપીયુ_કોર")) return 1;
    if (token_matches(parser, name, "sys_cpu_cores")) return 1;
    if (token_matches(parser, name, "સિસ્ટમ_મેમરી")) return 1;
    if (token_matches(parser, name, "sys_memory_usage")) return 1;
    if (token_matches(parser, name, "ડિસ્ક_જગ્યા")) return 1;
    if (token_matches(parser, name, "sys_disk_space")) return 1;
    if (token_matches(parser, name, "યુટીએફ૮_સામાન્ય")) return 1;
    if (token_matches(parser, name, "utf8_normalize")) return 1;
    if (token_matches(parser, name, "હેક્સ_એન્કોડ")) return 1;
    if (token_matches(parser, name, "hex_encode")) return 1;
    if (token_matches(parser, name, "હેક્સ_ડીકોડ")) return 1;
    if (token_matches(parser, name, "hex_decode")) return 1;
    if (token_matches(parser, name, "પ્યુનીકોડ_એન્કોડ")) return 1;
    if (token_matches(parser, name, "punycode_encode")) return 1;
    if (token_matches(parser, name, "પ્યુનીકોડ_ડીકોડ")) return 1;
    if (token_matches(parser, name, "punycode_decode")) return 1;
    if (token_matches(parser, name, "ફાઇલ_નિરીક્ષણ")) return 1;
    if (token_matches(parser, name, "fs_watch")) return 1;
    if (token_matches(parser, name, "ફાઇલ_નિરીક્ષણ_બંધ")) return 1;
    if (token_matches(parser, name, "fs_unwatch")) return 1;
    if (token_matches(parser, name, "ફાઇલ_ટચ")) return 1;
    if (token_matches(parser, name, "fs_touch")) return 1;
    if (token_matches(parser, name, "કામચલાઉ_ફાઇલ")) return 1;
    if (token_matches(parser, name, "fs_temp_file")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "matrix_dot")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_ઉલટાવવું")) return 1;
    if (token_matches(parser, name, "matrix_inv")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_નિશ્ચાયક")) return 1;
    if (token_matches(parser, name, "matrix_det")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_આઇગન")) return 1;
    if (token_matches(parser, name, "matrix_eigen")) return 1;
    if (token_matches(parser, name, "મેટ્રિક્સ_એસવીડી")) return 1;
    if (token_matches(parser, name, "matrix_svd")) return 1;
    if (token_matches(parser, name, "આંકડા_મધ્યસ્થ")) return 1;
    if (token_matches(parser, name, "stat_median")) return 1;
    if (token_matches(parser, name, "આંકડા_પ્રમાણિત_વિચલન")) return 1;
    if (token_matches(parser, name, "stat_stdev")) return 1;
    if (token_matches(parser, name, "આંકડા_ચતુર્થક")) return 1;
    if (token_matches(parser, name, "stat_quartiles")) return 1;
    if (token_matches(parser, name, "સામાન્ય_વિતરણ")) return 1;
    if (token_matches(parser, name, "stat_normal_cdf")) return 1;
    if (token_matches(parser, name, "સહસંબંધ")) return 1;
    if (token_matches(parser, name, "stat_correlation")) return 1;
    if (token_matches(parser, name, "આરપીસી_સર્વર_બનાવો")) return 1;
    if (token_matches(parser, name, "rpc_server_create")) return 1;
    if (token_matches(parser, name, "આરપીસી_સર્વર_સાંભળો")) return 1;
    if (token_matches(parser, name, "rpc_server_listen")) return 1;
    if (token_matches(parser, name, "આરપીસી_ક્લાયન્ટ_જોડો")) return 1;
    if (token_matches(parser, name, "rpc_client_connect")) return 1;
    if (token_matches(parser, name, "આરપીસી_બોલાવો")) return 1;
    if (token_matches(parser, name, "rpc_call")) return 1;
    if (token_matches(parser, name, "આરપીસી_ક્લાયન્ટ_બંધ")) return 1;
    if (token_matches(parser, name, "rpc_client_close")) return 1;
    if (token_matches(parser, name, "કેશ_બનાવો")) return 1;
    if (token_matches(parser, name, "cache_create")) return 1;
    if (token_matches(parser, name, "કેશ_ગોઠવો")) return 1;
    if (token_matches(parser, name, "cache_set")) return 1;
    if (token_matches(parser, name, "કેશ_મેળવો")) return 1;
    if (token_matches(parser, name, "cache_get")) return 1;
    if (token_matches(parser, name, "કેશ_કાઢી_નાખો")) return 1;
    if (token_matches(parser, name, "cache_del")) return 1;
    if (token_matches(parser, name, "કેશ_આંકડા")) return 1;
    if (token_matches(parser, name, "cache_stats")) return 1;
    if (token_matches(parser, name, "કેમીન્સ_ટ્રેન")) return 1;
    if (token_matches(parser, name, "kmeans_fit")) return 1;
    if (token_matches(parser, name, "કેમીન્સ_અનુમાન")) return 1;
    if (token_matches(parser, name, "kmeans_predict")) return 1;
    if (token_matches(parser, name, "નિર્ણય_વૃક્ષ_ટ્રેન")) return 1;
    if (token_matches(parser, name, "dtree_fit")) return 1;
    if (token_matches(parser, name, "નિર્ણય_વૃક્ષ_અનુમાન")) return 1;
    if (token_matches(parser, name, "dtree_predict")) return 1;
    if (token_matches(parser, name, "ચોકસાઈ_સ્કોર")) return 1;
    if (token_matches(parser, name, "ml_accuracy_score")) return 1;
    if (token_matches(parser, name, "ક્રોન_બનાવો")) return 1;
    if (token_matches(parser, name, "cron_create")) return 1;
    if (token_matches(parser, name, "ક્રોન_શરૂ")) return 1;
    if (token_matches(parser, name, "cron_start")) return 1;
    if (token_matches(parser, name, "ક્રોન_બંધ")) return 1;
    if (token_matches(parser, name, "cron_stop")) return 1;
    if (token_matches(parser, name, "આગામી_રન")) return 1;
    if (token_matches(parser, name, "cron_next_run")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_કમાન્ડ_શુદ્ધ")) return 1;
    if (token_matches(parser, name, "sec_sanitize_shell")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_બાઇનરી_ચકાસો")) return 1;
    if (token_matches(parser, name, "sec_validate_binary")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_પ્રક્રિયા_મર્યાદિત")) return 1;
    if (token_matches(parser, name, "sec_exec_restricted")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_કમાન્ડ_એસ્કેપ")) return 1;
    if (token_matches(parser, name, "sec_shell_escape")) return 1;
    if (token_matches(parser, name, "સેન્ડબોક્સ_શરૂ")) return 1;
    if (token_matches(parser, name, "sandbox_enter")) return 1;
    if (token_matches(parser, name, "સેન્ડબોક્સ_ચકાસો")) return 1;
    if (token_matches(parser, name, "sandbox_check_perm")) return 1;
    if (token_matches(parser, name, "સેન્ડબોક્સ_મેમરી_મર્યાદા")) return 1;
    if (token_matches(parser, name, "sandbox_set_max_memory")) return 1;
    if (token_matches(parser, name, "સેન્ડબોક્સ_સમય_મર્યાદા")) return 1;
    if (token_matches(parser, name, "sandbox_set_timeout")) return 1;
    if (token_matches(parser, name, "પાથ_પ્રમાણિત")) return 1;
    if (token_matches(parser, name, "path_canonical")) return 1;
    if (token_matches(parser, name, "પાથ_સુરક્ષિત_છે")) return 1;
    if (token_matches(parser, name, "path_is_safe")) return 1;
    if (token_matches(parser, name, "પાથ_સુરક્ષિત_જોડો")) return 1;
    if (token_matches(parser, name, "path_safe_join")) return 1;
    if (token_matches(parser, name, "ફાઇલ_સુરક્ષિત_કાઢી_નાખો")) return 1;
    if (token_matches(parser, name, "fs_secure_delete")) return 1;
    if (token_matches(parser, name, "સિમ્બોલિક_લિંક_સુરક્ષિત")) return 1;
    if (token_matches(parser, name, "fs_is_symlink_safe")) return 1;
    if (token_matches(parser, name, "દૂષિત_ચિહ્ન")) return 1;
    if (token_matches(parser, name, "taint_mark")) return 1;
    if (token_matches(parser, name, "દૂષિત_ચકાસો")) return 1;
    if (token_matches(parser, name, "taint_check")) return 1;
    if (token_matches(parser, name, "દૂષિત_શુદ્ધ")) return 1;
    if (token_matches(parser, name, "taint_cleanse")) return 1;
    if (token_matches(parser, name, "દૂષિત_અહેવાલ")) return 1;
    if (token_matches(parser, name, "taint_report")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_જેસન_સુરક્ષિત")) return 1;
    if (token_matches(parser, name, "sec_json_safe")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_એચમેક_ચકાસો")) return 1;
    if (token_matches(parser, name, "sec_verify_hmac")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_છુપાવો")) return 1;
    if (token_matches(parser, name, "sec_mask_sensitive")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_સીઆરસી૩૨")) return 1;
    if (token_matches(parser, name, "sec_crc32")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_ટોકન_સરખાવો")) return 1;
    if (token_matches(parser, name, "sec_token_compare")) return 1;
    if (token_matches(parser, name, "મેમરી_શૂન્ય")) return 1;
    if (token_matches(parser, name, "mem_zero")) return 1;
    if (token_matches(parser, name, "મેમરી_રક્ષિત")) return 1;
    if (token_matches(parser, name, "mem_guard_alloc")) return 1;
    if (token_matches(parser, name, "મેમરી_કેનેરી_ચકાસો")) return 1;
    if (token_matches(parser, name, "mem_canary_check")) return 1;
    if (token_matches(parser, name, "મેમરી_સુરક્ષિત_મુક્ત")) return 1;
    if (token_matches(parser, name, "mem_secure_free")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_ઓડિટ_નોંધ")) return 1;
    if (token_matches(parser, name, "sec_audit_log")) return 1;
    if (token_matches(parser, name, "વોસમ_એચટીએમએલ_નિકાસ")) return 1;
    if (token_matches(parser, name, "wasm_export_html")) return 1;
    if (token_matches(parser, name, "વોસમ_ડોમ_જોડાણ")) return 1;
    if (token_matches(parser, name, "wasm_dom_bind")) return 1;
    if (token_matches(parser, name, "વોસમ_મેમરી_વધારો")) return 1;
    if (token_matches(parser, name, "wasm_memory_grow")) return 1;
    if (token_matches(parser, name, "વોસમ_ટેક્સ્ટ_તપાસ")) return 1;
    if (token_matches(parser, name, "wasm_inspect_wat")) return 1;
    if (token_matches(parser, name, "ઓપ્ટ_અચળ_ગણતરી")) return 1;
    if (token_matches(parser, name, "opt_constant_fold")) return 1;
    if (token_matches(parser, name, "ઓપ્ટ_બિનજરૂરી_કોડ_હટાવો")) return 1;
    if (token_matches(parser, name, "opt_dead_code_strip")) return 1;
    if (token_matches(parser, name, "ઓપ્ટ_પીપહોલ")) return 1;
    if (token_matches(parser, name, "opt_peephole")) return 1;
    if (token_matches(parser, name, "ઓપ્ટ_ઇનલાઇન")) return 1;
    if (token_matches(parser, name, "opt_inline_heuristic")) return 1;
    if (token_matches(parser, name, "એઆઈ_સંપૂર્ણ")) return 1;
    if (token_matches(parser, name, "ai_completion")) return 1;
    if (token_matches(parser, name, "એઆઈ_સંવાદ")) return 1;
    if (token_matches(parser, name, "ai_chat")) return 1;
    if (token_matches(parser, name, "એઆઈ_એમ્બેડિંગ")) return 1;
    if (token_matches(parser, name, "ai_embedding")) return 1;
    if (token_matches(parser, name, "એઆઈ_કોસાઇન_સમાનતા")) return 1;
    if (token_matches(parser, name, "ai_cosine_similarity")) return 1;
    if (token_matches(parser, name, "એઆઈ_ટોકન_અંદાજ")) return 1;
    if (token_matches(parser, name, "ai_tokenize_estimate")) return 1;
    if (token_matches(parser, name, "એઆઈ_પ્રોમ્પ્ટ_નમૂનો")) return 1;
    if (token_matches(parser, name, "ai_prompt_template")) return 1;
    if (token_matches(parser, name, "એલએસપી_તપાસ")) return 1;
    if (token_matches(parser, name, "lsp_lint_code")) return 1;
    if (token_matches(parser, name, "એલએસપી_દસ્તાવેજ")) return 1;
    if (token_matches(parser, name, "lsp_hover_doc")) return 1;
    if (token_matches(parser, name, "એલએસપી_ટોકન્સ")) return 1;
    if (token_matches(parser, name, "lsp_semantic_tokens")) return 1;
    if (token_matches(parser, name, "સિસ્ટમ_એલટીએસ_માહિતી")) return 1;
    if (token_matches(parser, name, "sys_lts_info")) return 1;
    if (token_matches(parser, name, "રેજેક્સ_સરખાવો")) return 1;
    return 0;
}

static int is_builtin_v2(Parser *parser, Token name)
{
            /* === GujaratiLang v2.1.0 Ecosystem, Concurrency & ORM Built-ins === */
    if (token_matches(parser, name, "પેકેજ_શરૂ")) return 1;
    if (token_matches(parser, name, "pkg_init")) return 1;
    if (token_matches(parser, name, "પેકેજ_ઇન્સ્ટોલ")) return 1;
    if (token_matches(parser, name, "pkg_install")) return 1;
    if (token_matches(parser, name, "પેકેજ_લોક")) return 1;
    if (token_matches(parser, name, "pkg_lock")) return 1;
    if (token_matches(parser, name, "પેકેજ_આવૃત્તિ")) return 1;
    if (token_matches(parser, name, "pkg_version")) return 1;
    if (token_matches(parser, name, "પેકેજ_યાદી")) return 1;
    if (token_matches(parser, name, "pkg_list")) return 1;
    if (token_matches(parser, name, "પેકેજ_મેટાડેટા")) return 1;
    if (token_matches(parser, name, "પેકેજ_માહિતી")) return 1;
    if (token_matches(parser, name, "pkg_metadata")) return 1;

    if (token_matches(parser, name, "ચેનલ_બનાવો")) return 1;
    if (token_matches(parser, name, "channel_create")) return 1;
    if (token_matches(parser, name, "ચેનલ_મોકલો")) return 1;
    if (token_matches(parser, name, "channel_send")) return 1;
    if (token_matches(parser, name, "ચેનલ_મેળવો")) return 1;
    if (token_matches(parser, name, "channel_recv")) return 1;
    if (token_matches(parser, name, "ચેનલ_તપાસ")) return 1;
    if (token_matches(parser, name, "channel_poll")) return 1;
    if (token_matches(parser, name, "ચેનલ_બંધ")) return 1;
    if (token_matches(parser, name, "channel_close")) return 1;
    if (token_matches(parser, name, "એસિંક_કાર્ય_શરૂ")) return 1;
    if (token_matches(parser, name, "async_task_spawn")) return 1;

    if (token_matches(parser, name, "ડીબી_જોડાણ")) return 1;
    if (token_matches(parser, name, "db_connect")) return 1;
    if (token_matches(parser, name, "ડીબી_મેળવો")) return 1;
    if (token_matches(parser, name, "db_get")) return 1;
    if (token_matches(parser, name, "ડીબી_શોધો")) return 1;
    if (token_matches(parser, name, "db_find")) return 1;
    if (token_matches(parser, name, "ડીબી_શરત")) return 1;
    if (token_matches(parser, name, "db_where")) return 1;
    if (token_matches(parser, name, "ડીબી_ઉમેરો")) return 1;
    if (token_matches(parser, name, "db_insert")) return 1;
    if (token_matches(parser, name, "ડીબી_સુધારો")) return 1;
    if (token_matches(parser, name, "db_update")) return 1;
    if (token_matches(parser, name, "ડીબી_કાઢી_નાખો")) return 1;
    if (token_matches(parser, name, "db_delete")) return 1;
    if (token_matches(parser, name, "ડીબી_ગણતરી")) return 1;
    if (token_matches(parser, name, "ડીબી_મોડેલ")) return 1;
    if (token_matches(parser, name, "db_model")) return 1;

    if (token_matches(parser, name, "એઆઈ_સંવાદ_પ્રવાહ")) return 1;
    if (token_matches(parser, name, "ai_chat_stream")) return 1;
    if (token_matches(parser, name, "એનએન_ગાઢ")) return 1;
    if (token_matches(parser, name, "nn_dense")) return 1;
    if (token_matches(parser, name, "એનએન_પાછળ")) return 1;
    if (token_matches(parser, name, "nn_backward")) return 1;
    if (token_matches(parser, name, "એનએન_ઓપ્ટિમાઇઝર_એડમ")) return 1;
    if (token_matches(parser, name, "nn_optimizer_adam")) return 1;
    if (token_matches(parser, name, "એનએન_ક્રોસ_એન્ટ્રોપી")) return 1;
    if (token_matches(parser, name, "nn_loss_cross_entropy")) return 1;
    if (token_matches(parser, name, "ટેન્સર_બનાવો")) return 1;
    if (token_matches(parser, name, "tensor_create")) return 1;

    if (token_matches(parser, name, "ડીબગ_અટકો")) return 1;
    if (token_matches(parser, name, "debug_break")) return 1;
    if (token_matches(parser, name, "ડીબગ_સ્ટેક_ટ્રેસ")) return 1;
    if (token_matches(parser, name, "debug_stack_trace")) return 1;
    if (token_matches(parser, name, "ડીબગ_તપાસ")) return 1;
    if (token_matches(parser, name, "debug_inspect")) return 1;

    if (token_matches(parser, name, "બ્લેડ_રેન્ડર")) return 1;
    if (token_matches(parser, name, "blade_render")) return 1;
    if (token_matches(parser, name, "દ્રશ્ય")) return 1;
    if (token_matches(parser, name, "view")) return 1;
    if (token_matches(parser, name, "સીજીઆઈ_વિનંતી")) return 1;
    if (token_matches(parser, name, "cgi_request")) return 1;
    if (token_matches(parser, name, "કૂકી_સેટ")) return 1;
    if (token_matches(parser, name, "cookie_set")) return 1;
    if (token_matches(parser, name, "કૂકી_પાર્સ")) return 1;
    if (token_matches(parser, name, "cookie_parse")) return 1;
    if (token_matches(parser, name, "સીએસઆરએફ_ટોકન_બનાવો")) return 1;
    if (token_matches(parser, name, "csrf_token_generate")) return 1;
    if (token_matches(parser, name, "સીએસઆરએફ_ટોકન_ચકાસો")) return 1;
    if (token_matches(parser, name, "csrf_token_verify")) return 1;

            /* === GujaratiLang v2.2.0: Android Mobile APIs & Declarative UI === */
    if (token_matches(parser, name, "એન્ડ્રોઇડ_ટોસ્ટ")) return 1;
    if (token_matches(parser, name, "android_toast")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_સંવાદ")) return 1;
    if (token_matches(parser, name, "android_dialog")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_સૂચના")) return 1;
    if (token_matches(parser, name, "android_notify")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_ધ્રુજારી")) return 1;
    if (token_matches(parser, name, "android_vibrate")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_બેટરી")) return 1;
    if (token_matches(parser, name, "android_battery")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_સ્થાન")) return 1;
    if (token_matches(parser, name, "android_location")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_સાધન_માહિતી")) return 1;
    if (token_matches(parser, name, "android_device_info")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_નેટવર્ક_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "android_network_status")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_પસંદગી_લખો")) return 1;
    if (token_matches(parser, name, "android_pref_set")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_પસંદગી_મેળવો")) return 1;
    if (token_matches(parser, name, "android_pref_get")) return 1;

    if (token_matches(parser, name, "યુઆઈ_સ્તંભ")) return 1;
    if (token_matches(parser, name, "ui_column")) return 1;
    if (token_matches(parser, name, "યુઆઈ_પંક્તિ")) return 1;
    if (token_matches(parser, name, "ui_row")) return 1;
    if (token_matches(parser, name, "યુઆઈ_લખાણ")) return 1;
    if (token_matches(parser, name, "ui_text")) return 1;
    if (token_matches(parser, name, "યુઆઈ_બટન")) return 1;
    if (token_matches(parser, name, "ui_button")) return 1;
    if (token_matches(parser, name, "યુઆઈ_કાર્ડ")) return 1;
    if (token_matches(parser, name, "ui_card")) return 1;
    if (token_matches(parser, name, "યુઆઈ_ઇનપુટ")) return 1;
    if (token_matches(parser, name, "ui_input")) return 1;

            /* === GujaratiLang v2.5.0: 2D Canvas & Software Rasterizer === */
    if (token_matches(parser, name, "કેનવાસ_બનાવો")) return 1;
    if (token_matches(parser, name, "canvas_create")) return 1;
    if (token_matches(parser, name, "કેનવાસ_રંગ")) return 1;
    if (token_matches(parser, name, "canvas_fill_color")) return 1;
    if (token_matches(parser, name, "કેનવાસ_રેખા_રંગ")) return 1;
    if (token_matches(parser, name, "canvas_stroke_color")) return 1;
    if (token_matches(parser, name, "કેનવાસ_ચોરસ")) return 1;
    if (token_matches(parser, name, "canvas_draw_rect")) return 1;
    if (token_matches(parser, name, "કેનવાસ_વર્તુળ")) return 1;
    if (token_matches(parser, name, "canvas_draw_circle")) return 1;
    if (token_matches(parser, name, "કેનવાસ_રેખા")) return 1;
    if (token_matches(parser, name, "canvas_draw_line")) return 1;
    if (token_matches(parser, name, "કેનવાસ_લખાણ")) return 1;
    if (token_matches(parser, name, "canvas_draw_text")) return 1;
    if (token_matches(parser, name, "કેનવાસ_ચિત્ર_સાચવો")) return 1;
    if (token_matches(parser, name, "canvas_save_bmp")) return 1;
    if (token_matches(parser, name, "કેનવાસ_માહિતી")) return 1;
    if (token_matches(parser, name, "canvas_info")) return 1;

            /* === GujaratiLang v2.5.0: Desktop Windowing & Dialogs === */
    if (token_matches(parser, name, "વિન્ડો_ખોલો")) return 1;
    if (token_matches(parser, name, "window_open")) return 1;
    if (token_matches(parser, name, "સંદેશ_પેટી")) return 1;
    if (token_matches(parser, name, "window_message_box")) return 1;
    if (token_matches(parser, name, "ફાઇલ_પસંદ_ખોલો")) return 1;
    if (token_matches(parser, name, "file_picker_open")) return 1;
    if (token_matches(parser, name, "ફાઇલ_પસંદ_સાચવો")) return 1;
    if (token_matches(parser, name, "file_picker_save")) return 1;
    if (token_matches(parser, name, "audio_beep")) return 1;
    if (token_matches(parser, name, "audio_play")) return 1;

            /* === GujaratiLang v2.3.0: Android Reactive UI & Touch Engine === */
    if (token_matches(parser, name, "યુઆઈ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "ui_state")) return 1;
    if (token_matches(parser, name, "યુઆઈ_નેવિગેટ")) return 1;
    if (token_matches(parser, name, "ui_navigate")) return 1;
    if (token_matches(parser, name, "યુઆઈ_પાછા")) return 1;
    if (token_matches(parser, name, "ui_pop")) return 1;
    if (token_matches(parser, name, "યુઆઈ_ઇવેન્ટ")) return 1;
    if (token_matches(parser, name, "ui_dispatch_event")) return 1;

            /* === GujaratiLang v2.5.0: Cloud KV Cache (Redis-Style) === */
    if (token_matches(parser, name, "કેશ_લખો")) return 1;
    if (token_matches(parser, name, "kesh_lakho")) return 1;
    if (token_matches(parser, name, "cache_set")) return 1;
    if (token_matches(parser, name, "કેશ_મેળવો")) return 1;
    if (token_matches(parser, name, "kesh_melvo")) return 1;
    if (token_matches(parser, name, "cache_get")) return 1;
    if (token_matches(parser, name, "કેશ_છે")) return 1;
    if (token_matches(parser, name, "kesh_chhe")) return 1;
    if (token_matches(parser, name, "cache_has")) return 1;
    if (token_matches(parser, name, "કેશ_કાઢી_નાખો")) return 1;
    if (token_matches(parser, name, "kesh_kadhi_nakho")) return 1;
    if (token_matches(parser, name, "cache_delete")) return 1;
    if (token_matches(parser, name, "કેશ_વધારો")) return 1;
    if (token_matches(parser, name, "kesh_vadharo")) return 1;
    if (token_matches(parser, name, "cache_incr")) return 1;
    if (token_matches(parser, name, "કેશ_ઘટાડો")) return 1;
    if (token_matches(parser, name, "kesh_ghatado")) return 1;
    if (token_matches(parser, name, "cache_decr")) return 1;
    if (token_matches(parser, name, "કેશ_સાફ_કરો")) return 1;
    if (token_matches(parser, name, "kesh_saaf_karo")) return 1;
    if (token_matches(parser, name, "cache_flush")) return 1;
    if (token_matches(parser, name, "કેશ_સાચવો")) return 1;
    if (token_matches(parser, name, "kesh_sachvo")) return 1;
    if (token_matches(parser, name, "cache_persist")) return 1;
    if (token_matches(parser, name, "કેશ_લોડ")) return 1;
    if (token_matches(parser, name, "kesh_load")) return 1;
    if (token_matches(parser, name, "cache_load")) return 1;
    if (token_matches(parser, name, "કેશ_માહિતી")) return 1;
    if (token_matches(parser, name, "kesh_mahiti")) return 1;
    if (token_matches(parser, name, "cache_info")) return 1;

            /* === GujaratiLang v2.5.0: Distributed Pub/Sub & Binary Serialization === */
    if (token_matches(parser, name, "વિષય_બનાવો")) return 1;
    if (token_matches(parser, name, "vishay_banavo")) return 1;
    if (token_matches(parser, name, "pubsub_topic")) return 1;
    if (token_matches(parser, name, "સંદેશ_સાંભળો")) return 1;
    if (token_matches(parser, name, "sandesh_sambhalo")) return 1;
    if (token_matches(parser, name, "pubsub_subscribe")) return 1;
    if (token_matches(parser, name, "સંદેશ_મોકલો")) return 1;
    if (token_matches(parser, name, "sandesh_moklo")) return 1;
    if (token_matches(parser, name, "pubsub_publish")) return 1;
    if (token_matches(parser, name, "કતાર_ઉમેરો")) return 1;
    if (token_matches(parser, name, "katar_umero")) return 1;
    if (token_matches(parser, name, "queue_push")) return 1;
    if (token_matches(parser, name, "કતાર_કાઢો")) return 1;
    if (token_matches(parser, name, "katar_kadho")) return 1;
    if (token_matches(parser, name, "queue_pop")) return 1;
    if (token_matches(parser, name, "કતાર_કદ")) return 1;
    if (token_matches(parser, name, "katar_kad")) return 1;
    if (token_matches(parser, name, "queue_size")) return 1;
    if (token_matches(parser, name, "બાઈનરી_પેક")) return 1;
    if (token_matches(parser, name, "binary_pack")) return 1;
    if (token_matches(parser, name, "બાઈનરી_અનપેક")) return 1;
    if (token_matches(parser, name, "binary_unpack")) return 1;

            /* === GujaratiLang v2.5.0: Android Part 2 Hardware & Local SQLite === */
    if (token_matches(parser, name, "એન્ડ્રોઇડ_કેમેરો")) return 1;
    if (token_matches(parser, name, "android_kamero")) return 1;
    if (token_matches(parser, name, "android_camera_capture")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_છબી_પસંદ")) return 1;
    if (token_matches(parser, name, "android_chhabi_pasand")) return 1;
    if (token_matches(parser, name, "android_pick_image")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_સેન્સર")) return 1;
    if (token_matches(parser, name, "android_sensor")) return 1;
    if (token_matches(parser, name, "android_sensor_read")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_અવાજ_રેકોર્ડ")) return 1;
    if (token_matches(parser, name, "android_avaj_record")) return 1;
    if (token_matches(parser, name, "android_audio_record")) return 1;
    if (token_matches(parser, name, "યુઆઈ_વેબવ્યૂ")) return 1;
    if (token_matches(parser, name, "ui_webview")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_ડેટાબેઝ_પાથ")) return 1;
    if (token_matches(parser, name, "android_database_path")) return 1;
    if (token_matches(parser, name, "android_sqlite_path")) return 1;

            /* === GujaratiLang v2.5.0 LTS: AOT Compiler, FFI & Enterprise Mobile === */
    if (token_matches(parser, name, "કમ્પાઇલર_લક્ષ્ય")) return 1;
    if (token_matches(parser, name, "compiler_lakshya")) return 1;
    if (token_matches(parser, name, "compiler_target")) return 1;
    if (token_matches(parser, name, "કમ્પાઇલર_બનાવો")) return 1;
    if (token_matches(parser, name, "compiler_banavo")) return 1;
    if (token_matches(parser, name, "compiler_emit")) return 1;
    if (token_matches(parser, name, "લાઇબ્રેરી_ખોલો")) return 1;
    if (token_matches(parser, name, "library_kholo")) return 1;
    if (token_matches(parser, name, "ffi_open")) return 1;
    if (token_matches(parser, name, "ફંક્શન_જોડો")) return 1;
    if (token_matches(parser, name, "function_jodo")) return 1;
    if (token_matches(parser, name, "ffi_bind")) return 1;
    if (token_matches(parser, name, "ફંક્શન_ચલાવો")) return 1;
    if (token_matches(parser, name, "function_chalavo")) return 1;
    if (token_matches(parser, name, "ffi_call")) return 1;
    if (token_matches(parser, name, "લાઇબ્રેરી_બંધ")) return 1;
    if (token_matches(parser, name, "library_bandh")) return 1;
    if (token_matches(parser, name, "ffi_close")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_બાયોમેટ્રિક")) return 1;
    if (token_matches(parser, name, "android_biometric")) return 1;
    if (token_matches(parser, name, "android_biometric_auth")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_પુશ_સૂચના")) return 1;
    if (token_matches(parser, name, "android_push_suchana")) return 1;
    if (token_matches(parser, name, "android_push_notify")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_કાર્ય_શેડ્યૂલ")) return 1;
    if (token_matches(parser, name, "android_karya_schedule")) return 1;
    if (token_matches(parser, name, "android_work_schedule")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_કીસ્ટોર_લખો")) return 1;
    if (token_matches(parser, name, "android_keystore_lakho")) return 1;
    if (token_matches(parser, name, "android_keystore_secure")) return 1;
    if (token_matches(parser, name, "એન્ડ્રોઇડ_કીસ્ટોર_વાંચો")) return 1;
    if (token_matches(parser, name, "android_keystore_vancho")) return 1;
    if (token_matches(parser, name, "android_keystore_read")) return 1;
    if (token_matches(parser, name, "એલટીએસ_ખાતરી")) return 1;
    if (token_matches(parser, name, "lts_khatari")) return 1;
    if (token_matches(parser, name, "lts_guarantees")) return 1;

            /* === GujaratiLang v2.8.0: Kasauti (કસોટી) Browser Testing Suite === */
    if (token_matches(parser, name, "કસોટી_ખોલો")) return 1;
    if (token_matches(parser, name, "kasauti_kholo")) return 1;
    if (token_matches(parser, name, "kasauti_open")) return 1;
    if (token_matches(parser, name, "kasauti_browse")) return 1;
    if (token_matches(parser, name, "કસોટી_મુલાકાત")) return 1;
    if (token_matches(parser, name, "kasauti_mulakat")) return 1;
    if (token_matches(parser, name, "kasauti_visit")) return 1;
    if (token_matches(parser, name, "કસોટી_લખો")) return 1;
    if (token_matches(parser, name, "kasauti_lakho")) return 1;
    if (token_matches(parser, name, "kasauti_type")) return 1;
    if (token_matches(parser, name, "કસોટી_દબાવો")) return 1;
    if (token_matches(parser, name, "kasauti_dabavo")) return 1;
    if (token_matches(parser, name, "kasauti_press")) return 1;
    if (token_matches(parser, name, "કસોટી_ક્લિક")) return 1;
    if (token_matches(parser, name, "kasauti_click")) return 1;
    if (token_matches(parser, name, "કસોટી_પસંદ")) return 1;
    if (token_matches(parser, name, "kasauti_pasand")) return 1;
    if (token_matches(parser, name, "kasauti_select")) return 1;
    if (token_matches(parser, name, "કસોટી_ખાતરી_જોવા_મળ્યું")) return 1;
    if (token_matches(parser, name, "kasauti_tapas_jova_malyu")) return 1;
    if (token_matches(parser, name, "kasauti_assert_see")) return 1;
    if (token_matches(parser, name, "કસોટી_ખાતરી_નથી_દેખાતું")) return 1;
    if (token_matches(parser, name, "kasauti_tapas_nathi_dikhata")) return 1;
    if (token_matches(parser, name, "kasauti_assert_dont_see")) return 1;
    if (token_matches(parser, name, "કસોટી_ખાતરી_પાથ")) return 1;
    if (token_matches(parser, name, "kasauti_tapas_path")) return 1;
    if (token_matches(parser, name, "kasauti_assert_path")) return 1;
    if (token_matches(parser, name, "કસોટી_ખાતરી_શીર્ષક")) return 1;
    if (token_matches(parser, name, "kasauti_tapas_shirshak")) return 1;
    if (token_matches(parser, name, "kasauti_assert_title")) return 1;
    if (token_matches(parser, name, "કસોટી_ખાતરી_હાજર")) return 1;
    if (token_matches(parser, name, "kasauti_tapas_hajar")) return 1;
    if (token_matches(parser, name, "kasauti_assert_present")) return 1;
    if (token_matches(parser, name, "કસોટી_સ્ક્રીનશોટ")) return 1;
    if (token_matches(parser, name, "kasauti_chhabi")) return 1;
    if (token_matches(parser, name, "kasauti_screenshot")) return 1;
    if (token_matches(parser, name, "કસોટી_કૂકી")) return 1;
    if (token_matches(parser, name, "kasauti_kuki")) return 1;
    if (token_matches(parser, name, "kasauti_cookie")) return 1;
    if (token_matches(parser, name, "કસોટી_બંધ")) return 1;
    if (token_matches(parser, name, "kasauti_bandh")) return 1;
    if (token_matches(parser, name, "kasauti_close")) return 1;
            /* === GujaratiLang v2.8.0: Mandhan, Garvi, Samvad & Saransh === */
    if (token_matches(parser, name, "યોજના_બનાવો")) return 1;
    if (token_matches(parser, name, "yojana_banavo")) return 1;
    if (token_matches(parser, name, "schema_create")) return 1;
    if (token_matches(parser, name, "mandhan_create")) return 1;
    if (token_matches(parser, name, "યોજના_કાઢો")) return 1;
    if (token_matches(parser, name, "yojana_kadho")) return 1;
    if (token_matches(parser, name, "schema_drop")) return 1;
    if (token_matches(parser, name, "mandhan_drop")) return 1;
    if (token_matches(parser, name, "યોજના_નામ_બદલો")) return 1;
    if (token_matches(parser, name, "schema_rename")) return 1;
    if (token_matches(parser, name, "ડીબી_બીજ")) return 1;
    if (token_matches(parser, name, "db_seed")) return 1;
    if (token_matches(parser, name, "mandhan_seed")) return 1;

    if (token_matches(parser, name, "ગરવી_બનાવો")) return 1;
    if (token_matches(parser, name, "garvi_banavo")) return 1;
    if (token_matches(parser, name, "garvi_create")) return 1;
    if (token_matches(parser, name, "ગરવી_કોર્સ")) return 1;
    if (token_matches(parser, name, "garvi_cors")) return 1;
    if (token_matches(parser, name, "ગરવી_લોગ")) return 1;
    if (token_matches(parser, name, "garvi_logger")) return 1;
    if (token_matches(parser, name, "ગરવી_દર_મર્યાદા")) return 1;
    if (token_matches(parser, name, "garvi_rate_limit")) return 1;
    if (token_matches(parser, name, "ગરવી_જેડબલ્યુટી")) return 1;
    if (token_matches(parser, name, "garvi_jwt_auth")) return 1;

    if (token_matches(parser, name, "સંવાદ_મોડેલ")) return 1;
    if (token_matches(parser, name, "samvad_model")) return 1;
    if (token_matches(parser, name, "સંવાદ_પ્રવાહ")) return 1;
    if (token_matches(parser, name, "samvad_stream")) return 1;
    if (token_matches(parser, name, "સંવાદ_વાર્તાલાપ")) return 1;
    if (token_matches(parser, name, "samvad_chat")) return 1;
    if (token_matches(parser, name, "સંવાદ_સાધન")) return 1;
    if (token_matches(parser, name, "samvad_tool_register")) return 1;
    if (token_matches(parser, name, "સંવાદ_સ્થાનિક")) return 1;
    if (token_matches(parser, name, "samvad_local_open")) return 1;

    if (token_matches(parser, name, "સારાંશ_બનાવો")) return 1;
    if (token_matches(parser, name, "saransh_build")) return 1;

            /* === GujaratiLang v2.9.0: Pravah, Shilp, Vidyut & Yantra === */
    if (token_matches(parser, name, "પ્રવાહ_ઉત્પાદક")) return 1;
    if (token_matches(parser, name, "pravah_producer")) return 1;
    if (token_matches(parser, name, "પ્રવાહ_ગ્રાહક")) return 1;
    if (token_matches(parser, name, "pravah_consumer")) return 1;
    if (token_matches(parser, name, "પ્રવાહ_મોકલો")) return 1;
    if (token_matches(parser, name, "pravah_send")) return 1;
    if (token_matches(parser, name, "પ્રવાહ_મેળવો")) return 1;
    if (token_matches(parser, name, "pravah_poll")) return 1;
    if (token_matches(parser, name, "પ્રવાહ_સ્વીકાર")) return 1;
    if (token_matches(parser, name, "pravah_commit")) return 1;
    if (token_matches(parser, name, "પ્રવાહ_મૃત_પત્ર")) return 1;
    if (token_matches(parser, name, "pravah_dlq")) return 1;
    if (token_matches(parser, name, "પ્રવાહ_સમય_બારી")) return 1;
    if (token_matches(parser, name, "pravah_window")) return 1;

    if (token_matches(parser, name, "શિલ્પ_દ્રશ્ય")) return 1;
    if (token_matches(parser, name, "shilp_scene")) return 1;
    if (token_matches(parser, name, "શિલ્પ_માર્ગ")) return 1;
    if (token_matches(parser, name, "shilp_draw_path")) return 1;
    if (token_matches(parser, name, "શિલ્પ_લખાણ")) return 1;
    if (token_matches(parser, name, "shilp_draw_text")) return 1;
    if (token_matches(parser, name, "શિલ્પ_રૂપાંતરણ")) return 1;
    if (token_matches(parser, name, "shilp_transform")) return 1;
    if (token_matches(parser, name, "શિલ્પ_ઢાળ")) return 1;
    if (token_matches(parser, name, "shilp_gradient")) return 1;
    if (token_matches(parser, name, "શિલ્પ_નિકાસ_svg")) return 1;
    if (token_matches(parser, name, "shilp_export_svg")) return 1;
    if (token_matches(parser, name, "શિલ્પ_નિકાસ_png")) return 1;
    if (token_matches(parser, name, "shilp_export_png")) return 1;

    if (token_matches(parser, name, "વિદ્યુત_ક્લસ્ટર")) return 1;
    if (token_matches(parser, name, "vidyut_cluster")) return 1;
    if (token_matches(parser, name, "વિદ્યુત_રાફ્ટ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "vidyut_raft_state")) return 1;
    if (token_matches(parser, name, "વિદ્યુત_તાળું_મેળવો")) return 1;
    if (token_matches(parser, name, "vidyut_dlock_acquire")) return 1;
    if (token_matches(parser, name, "વિદ્યુત_તાળું_છોડો")) return 1;
    if (token_matches(parser, name, "vidyut_dlock_release")) return 1;
    if (token_matches(parser, name, "વિદ્યુત_અભિનેતા")) return 1;
    if (token_matches(parser, name, "vidyut_actor_spawn")) return 1;
    if (token_matches(parser, name, "વિદ્યુત_સંદેશ")) return 1;
    if (token_matches(parser, name, "vidyut_actor_send")) return 1;

    if (token_matches(parser, name, "યંત્ર_વેક્ટર_ડીબી")) return 1;
    if (token_matches(parser, name, "yantra_vector_db")) return 1;
    if (token_matches(parser, name, "યંત્ર_દાખલ")) return 1;
    if (token_matches(parser, name, "yantra_insert")) return 1;
    if (token_matches(parser, name, "યંત્ર_શોધ")) return 1;
    if (token_matches(parser, name, "yantra_search")) return 1;
    if (token_matches(parser, name, "યંત્ર_એમ્બેડ")) return 1;
    if (token_matches(parser, name, "yantra_embed_text")) return 1;
    if (token_matches(parser, name, "યંત્ર_કોસાઈન")) return 1;
    if (token_matches(parser, name, "yantra_cosine")) return 1;
    if (token_matches(parser, name, "યંત્ર_સંકર_શોધ")) return 1;
    if (token_matches(parser, name, "yantra_hybrid_rank")) return 1;

            /* === GujaratiLang v2.8.0: Tarang, Setu, Kasauti v2 & Suraksha v2 === */
    if (token_matches(parser, name, "તરંગ_ડબલ્યુએસ_સર્વર")) return 1;
    if (token_matches(parser, name, "tarang_ws_server")) return 1;
    if (token_matches(parser, name, "તરંગ_ડબલ્યુએસ_ક્લાયન્ટ")) return 1;
    if (token_matches(parser, name, "tarang_ws_client")) return 1;
    if (token_matches(parser, name, "તરંગ_મોકલો")) return 1;
    if (token_matches(parser, name, "tarang_ws_send")) return 1;
    if (token_matches(parser, name, "તરંગ_પ્રસારણ")) return 1;
    if (token_matches(parser, name, "tarang_ws_broadcast")) return 1;
    if (token_matches(parser, name, "તરંગ_એસએસઈ")) return 1;
    if (token_matches(parser, name, "tarang_sse_stream")) return 1;
    if (token_matches(parser, name, "તરંગ_રૂમ_જોડાવો")) return 1;
    if (token_matches(parser, name, "tarang_room_join")) return 1;
    if (token_matches(parser, name, "તરંગ_રૂમ_છોડો")) return 1;
    if (token_matches(parser, name, "tarang_room_leave")) return 1;

    if (token_matches(parser, name, "સેતુ_યોજના")) return 1;
    if (token_matches(parser, name, "setu_schema")) return 1;
    if (token_matches(parser, name, "સેતુ_પૂછપરછ")) return 1;
    if (token_matches(parser, name, "setu_query")) return 1;
    if (token_matches(parser, name, "સેતુ_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "setu_mutation")) return 1;
    if (token_matches(parser, name, "સેતુ_ગ્રાહક")) return 1;
    if (token_matches(parser, name, "setu_subscription")) return 1;
    if (token_matches(parser, name, "સેતુ_ઇન્ટરફેસ")) return 1;
    if (token_matches(parser, name, "setu_graphiql_html")) return 1;
    if (token_matches(parser, name, "સેતુ_ડેટાલોડર")) return 1;
    if (token_matches(parser, name, "setu_dataloader")) return 1;
    if (token_matches(parser, name, "સેતુ_ફેડરેશન")) return 1;
    if (token_matches(parser, name, "setu_federation")) return 1;

    if (token_matches(parser, name, "કસોટી_ચિત્ર_તફાવત")) return 1;
    if (token_matches(parser, name, "kasauti_diff_visual")) return 1;
    if (token_matches(parser, name, "કસોટી_મોક_સર્વર")) return 1;
    if (token_matches(parser, name, "kasauti_mock_http")) return 1;
    if (token_matches(parser, name, "કસોટી_વિનંતી_અટકાવો")) return 1;
    if (token_matches(parser, name, "kasauti_intercept_request")) return 1;
    if (token_matches(parser, name, "કસોટી_ઉપકરણ")) return 1;
    if (token_matches(parser, name, "kasauti_emulate_device")) return 1;
    if (token_matches(parser, name, "કસોટી_ઓડિટ")) return 1;
    if (token_matches(parser, name, "kasauti_lighthouse_audit")) return 1;
    if (token_matches(parser, name, "કસોટી_હાર્_નિકાસ")) return 1;
    if (token_matches(parser, name, "kasauti_har_export")) return 1;

    if (token_matches(parser, name, "સુરક્ષા_ઓઓથ")) return 1;
    if (token_matches(parser, name, "suraksha_oauth_provider")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_ભૂમિકા")) return 1;
    if (token_matches(parser, name, "suraksha_rbac_role")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_પરવાનગી")) return 1;
    if (token_matches(parser, name, "suraksha_rbac_can")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_તિજોરી_ગુપ્ત")) return 1;
    if (token_matches(parser, name, "suraksha_vault_encrypt")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_તિજોરી_પ્રગટ")) return 1;
    if (token_matches(parser, name, "suraksha_vault_decrypt")) return 1;
    if (token_matches(parser, name, "સુરક્ષા_કી_બદલો")) return 1;
    if (token_matches(parser, name, "suraksha_api_key_rotate")) return 1;

    if (token_matches(parser, name, "regex_match")) return 1;
    if (token_matches(parser, name, "રેજેક્સ_શોધો")) return 1;
    if (token_matches(parser, name, "regex_find")) return 1;
    if (token_matches(parser, name, "રેજેક્સ_બદલો")) return 1;
    if (token_matches(parser, name, "regex_replace")) return 1;
    if (token_matches(parser, name, "રેજેક્સ_વિભાજન")) return 1;
    if (token_matches(parser, name, "regex_split")) return 1;
    if (token_matches(parser, name, "રેજેક્સ_બધા")) return 1;
    if (token_matches(parser, name, "regex_all")) return 1;
    if (token_matches(parser, name, "અવાજ_બીપ")) return 1;
    if (token_matches(parser, name, "sound_beep")) return 1;
    if (token_matches(parser, name, "સુર_વગાડો")) return 1;
    if (token_matches(parser, name, "sound_melody")) return 1;
    if (token_matches(parser, name, "ઓડિયો_બનાવો")) return 1;
    if (token_matches(parser, name, "wav_create")) return 1;
    if (token_matches(parser, name, "ઓડિયો_વાંચો")) return 1;
    if (token_matches(parser, name, "wav_read")) return 1;
    if (token_matches(parser, name, "ઓડિયો_ચલાવો")) return 1;
    if (token_matches(parser, name, "sound_play_file")) return 1;
    if (token_matches(parser, name, "એઈએસ_ગુપ્ત")) return 1;
    if (token_matches(parser, name, "aes_encrypt")) return 1;
    if (token_matches(parser, name, "એઈએસ_પ્રગટ")) return 1;
    if (token_matches(parser, name, "aes_decrypt")) return 1;
    if (token_matches(parser, name, "ટીઓટીપી_બનાવો")) return 1;
    if (token_matches(parser, name, "totp_generate")) return 1;
    if (token_matches(parser, name, "ટીઓટીપી_ચકાસો")) return 1;
    if (token_matches(parser, name, "totp_verify")) return 1;
    if (token_matches(parser, name, "એચમેક_શા૨૫૬")) return 1;
    if (token_matches(parser, name, "hmac_sha256")) return 1;
    if (token_matches(parser, name, "દબાવો_ડેટા")) return 1;
    if (token_matches(parser, name, "zip_compress")) return 1;
    if (token_matches(parser, name, "ખોલો_ડેટા")) return 1;
    if (token_matches(parser, name, "zip_decompress")) return 1;
    if (token_matches(parser, name, "ઝિપ_ફાઇલ_બનાવો")) return 1;
    if (token_matches(parser, name, "zip_create")) return 1;
    if (token_matches(parser, name, "ઝિપ_ફાઇલ_ખોલો")) return 1;
    if (token_matches(parser, name, "zip_extract")) return 1;
    if (token_matches(parser, name, "ઝિપ_ફાઇલ_સૂચિ")) return 1;
    if (token_matches(parser, name, "zip_list")) return 1;
    if (token_matches(parser, name, "ડિબગ_તપાસ")) return 1;
    if (token_matches(parser, name, "debug_trace")) return 1;
    if (token_matches(parser, name, "રોકાણ_બિંદુ")) return 1;
    if (token_matches(parser, name, "debug_breakpoint")) return 1;
    if (token_matches(parser, name, "મેમરી_માહિતી")) return 1;
    if (token_matches(parser, name, "memory_info")) return 1;
    return 0;
}

static int is_builtin_v3(Parser *parser, Token name)
{
            /* === GujaratiLang v3.8.0: Yantram & Gati (Robotics, ROS2 DDS, LiDAR SLAM, PID & Drone MAVLink) === */
    if (token_matches(parser, name, "યંત્રમ_નોડ_બનાવો")) return 1;
    if (token_matches(parser, name, "ros2_node_create")) return 1;
    if (token_matches(parser, name, "yantram_node_banavo")) return 1;
    if (token_matches(parser, name, "યંત્રમ_પ્રકાશક_બનાવો")) return 1;
    if (token_matches(parser, name, "ros2_publisher_create")) return 1;
    if (token_matches(parser, name, "yantram_prakashak_banavo")) return 1;
    if (token_matches(parser, name, "યંત્રમ_ગ્રાહક_બનાવો")) return 1;
    if (token_matches(parser, name, "ros2_subscriber_create")) return 1;
    if (token_matches(parser, name, "yantram_grahak_banavo")) return 1;
    if (token_matches(parser, name, "યંત્રમ_સંદેશો_મોકલો")) return 1;
    if (token_matches(parser, name, "ros2_publish_msg")) return 1;
    if (token_matches(parser, name, "yantram_sandesho_moklo")) return 1;
    if (token_matches(parser, name, "યંત્રમ_સ્પિન_એકવાર")) return 1;
    if (token_matches(parser, name, "ros2_spin_once")) return 1;
    if (token_matches(parser, name, "yantram_spin_ekvar")) return 1;
    if (token_matches(parser, name, "યંત્રમ_સીડીઆર_એન્કોડ")) return 1;
    if (token_matches(parser, name, "ros2_cdr_serialize")) return 1;
    if (token_matches(parser, name, "yantram_cdr_serialize")) return 1;
    if (token_matches(parser, name, "યંત્રમ_જીવનચક્ર_સેટ")) return 1;
    if (token_matches(parser, name, "ros2_lifecycle_set")) return 1;
    if (token_matches(parser, name, "yantram_lifecycle_set")) return 1;

    if (token_matches(parser, name, "માર્ગ_ગ્રીડ_બનાવો")) return 1;
    if (token_matches(parser, name, "slam_grid_create")) return 1;
    if (token_matches(parser, name, "marg_grid_banavo")) return 1;
    if (token_matches(parser, name, "માર્ગ_પોઇન્ટ_ક્લાઉડ")) return 1;
    if (token_matches(parser, name, "slam_point_cloud_filter")) return 1;
    if (token_matches(parser, name, "marg_point_cloud")) return 1;
    if (token_matches(parser, name, "માર્ગ_શોધો")) return 1;
    if (token_matches(parser, name, "slam_astar_pathfind")) return 1;
    if (token_matches(parser, name, "marg_shodho")) return 1;
    if (token_matches(parser, name, "માર્ગ_રોબોટ_સ્થાન")) return 1;
    if (token_matches(parser, name, "slam_robot_pose")) return 1;
    if (token_matches(parser, name, "marg_robot_sthan")) return 1;
    if (token_matches(parser, name, "માર્ગ_ગ્રીડ_અપડેટ")) return 1;
    if (token_matches(parser, name, "slam_occupancy_update")) return 1;
    if (token_matches(parser, name, "marg_grid_update")) return 1;
    if (token_matches(parser, name, "માર્ગ_રેકાસ્ટ_સ્કેન")) return 1;
    if (token_matches(parser, name, "slam_raycast_scan")) return 1;
    if (token_matches(parser, name, "marg_raycast_scan")) return 1;
    if (token_matches(parser, name, "માર્ગ_આરઆરટી_પ્લાન")) return 1;
    if (token_matches(parser, name, "slam_rrt_plan")) return 1;
    if (token_matches(parser, name, "marg_rrt_plan")) return 1;

    if (token_matches(parser, name, "ચાલક_પીઆઈડી_બનાવો")) return 1;
    if (token_matches(parser, name, "motor_pid_create")) return 1;
    if (token_matches(parser, name, "chalak_pid_banavo")) return 1;
    if (token_matches(parser, name, "ચાલક_પીઆઈડી_અપડેટ")) return 1;
    if (token_matches(parser, name, "motor_pid_update")) return 1;
    if (token_matches(parser, name, "chalak_pid_update")) return 1;
    if (token_matches(parser, name, "ચાલક_ગતિ_યોજના")) return 1;
    if (token_matches(parser, name, "motor_trajectory_plan")) return 1;
    if (token_matches(parser, name, "chalak_gati_yojana")) return 1;
    if (token_matches(parser, name, "ચાલક_રોબોટ_હાથ_ગણતરી")) return 1;
    if (token_matches(parser, name, "motor_inverse_kinematics")) return 1;
    if (token_matches(parser, name, "chalak_robot_hath_ganatari")) return 1;
    if (token_matches(parser, name, "ચાલક_આગળ_ગણતરી")) return 1;
    if (token_matches(parser, name, "motor_forward_kinematics")) return 1;
    if (token_matches(parser, name, "chalak_forward_kinematics")) return 1;
    if (token_matches(parser, name, "ચાલક_એનકોડર_વાંચો")) return 1;
    if (token_matches(parser, name, "motor_encoder_read")) return 1;
    if (token_matches(parser, name, "chalak_encoder_vancho")) return 1;

    if (token_matches(parser, name, "ઉડાન_જોડાણ")) return 1;
    if (token_matches(parser, name, "drone_mavlink_connect")) return 1;
    if (token_matches(parser, name, "udan_jodan")) return 1;
    if (token_matches(parser, name, "ઉડાન_હૃદયસ્પંદન")) return 1;
    if (token_matches(parser, name, "drone_mavlink_heartbeat")) return 1;
    if (token_matches(parser, name, "udan_hrudayspandan")) return 1;
    if (token_matches(parser, name, "ઉડાન_વેપોઇન્ટ")) return 1;
    if (token_matches(parser, name, "drone_waypoint_add")) return 1;
    if (token_matches(parser, name, "udan_waypoint")) return 1;
    if (token_matches(parser, name, "ઉડાન_સેન્સર_મિશ્રણ")) return 1;
    if (token_matches(parser, name, "drone_sensor_fusion")) return 1;
    if (token_matches(parser, name, "udan_sensor_mishran")) return 1;
    if (token_matches(parser, name, "ઉડાન_સલામતી_તપાસ")) return 1;
    if (token_matches(parser, name, "drone_failsafe_check")) return 1;
    if (token_matches(parser, name, "udan_salamati_tapas")) return 1;
    if (token_matches(parser, name, "ઉડાન_આર્મ")) return 1;
    if (token_matches(parser, name, "drone_arm_throttle")) return 1;
    if (token_matches(parser, name, "udan_arm")) return 1;

            /* === GujaratiLang v3.7.0: Satya & Shuddhi (Borrow Checker, SMT Solver, Contracts & Race Detector) === */
    if (token_matches(parser, name, "શુદ્ધિ_માલિક_બનાવો")) return 1;
    if (token_matches(parser, name, "borrow_owner_create")) return 1;
    if (token_matches(parser, name, "shuddhi_malik_banavo")) return 1;
    if (token_matches(parser, name, "શુદ્ધિ_ઉધાર_સ્થિર")) return 1;
    if (token_matches(parser, name, "borrow_ref_immutable")) return 1;
    if (token_matches(parser, name, "shuddhi_udhar_sthir")) return 1;
    if (token_matches(parser, name, "શુદ્ધિ_ઉધાર_બદલાવ")) return 1;
    if (token_matches(parser, name, "borrow_ref_mutable")) return 1;
    if (token_matches(parser, name, "shuddhi_udhar_badlav")) return 1;
    if (token_matches(parser, name, "શુદ્ધિ_આયુષ્ય_તપાસ")) return 1;
    if (token_matches(parser, name, "borrow_lifetime_check")) return 1;
    if (token_matches(parser, name, "shuddhi_ayushya_tapas")) return 1;
    if (token_matches(parser, name, "શુદ્ધિ_મુક્ત_કરો")) return 1;
    if (token_matches(parser, name, "borrow_release")) return 1;
    if (token_matches(parser, name, "shuddhi_mukta_karo")) return 1;
    if (token_matches(parser, name, "શુદ્ધિ_માલિક_બદલો")) return 1;
    if (token_matches(parser, name, "borrow_move")) return 1;
    if (token_matches(parser, name, "shuddhi_malik_badlo")) return 1;
    if (token_matches(parser, name, "શુદ્ધિ_તપાસ_લીક")) return 1;
    if (token_matches(parser, name, "borrow_check_leaks")) return 1;
    if (token_matches(parser, name, "shuddhi_tapas_leaks")) return 1;

    if (token_matches(parser, name, "સત્ય_સોલ્વર_બનાવો")) return 1;
    if (token_matches(parser, name, "smt_solver_create")) return 1;
    if (token_matches(parser, name, "satya_solver_banavo")) return 1;
    if (token_matches(parser, name, "સત્ય_સૂત્ર_ઉમેરો")) return 1;
    if (token_matches(parser, name, "smt_assert_formula")) return 1;
    if (token_matches(parser, name, "satya_sutra_umero")) return 1;
    if (token_matches(parser, name, "સત્ય_તપાસ_સંતોષ")) return 1;
    if (token_matches(parser, name, "smt_check_sat")) return 1;
    if (token_matches(parser, name, "satya_tapas_santosh")) return 1;
    if (token_matches(parser, name, "સત્ય_મોડેલ_મેળવો")) return 1;
    if (token_matches(parser, name, "smt_get_model")) return 1;
    if (token_matches(parser, name, "satya_model_melvo")) return 1;
    if (token_matches(parser, name, "સત્ય_સાબિત_કરો")) return 1;
    if (token_matches(parser, name, "smt_prove_invariant")) return 1;
    if (token_matches(parser, name, "satya_sabit_karo")) return 1;
    if (token_matches(parser, name, "સત્ય_બાઉન્ડ્સ_તપાસ")) return 1;
    if (token_matches(parser, name, "smt_verify_bounds")) return 1;
    if (token_matches(parser, name, "satya_bounds_tapas")) return 1;
    if (token_matches(parser, name, "સત્ય_આગમન_સાબિત")) return 1;
    if (token_matches(parser, name, "smt_prove_induction")) return 1;
    if (token_matches(parser, name, "satya_aagman_sabit")) return 1;

    if (token_matches(parser, name, "પ્રમાણ_પૂર્વશરત")) return 1;
    if (token_matches(parser, name, "praman_requires")) return 1;
    if (token_matches(parser, name, "praman_purvasharat")) return 1;
    if (token_matches(parser, name, "પ્રમાણ_પરિણામ_શરત")) return 1;
    if (token_matches(parser, name, "praman_ensures")) return 1;
    if (token_matches(parser, name, "praman_parinam_sharat")) return 1;
    if (token_matches(parser, name, "પ્રમાણ_અચળ_નિયમ")) return 1;
    if (token_matches(parser, name, "praman_invariant")) return 1;
    if (token_matches(parser, name, "praman_achal_niyam")) return 1;
    if (token_matches(parser, name, "પ્રમાણ_લૂપ_ચકાસણી")) return 1;
    if (token_matches(parser, name, "praman_loop_variant")) return 1;
    if (token_matches(parser, name, "praman_loop_tapas")) return 1;
    if (token_matches(parser, name, "પ્રમાણ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "praman_status")) return 1;
    if (token_matches(parser, name, "praman_sthiti")) return 1;
    if (token_matches(parser, name, "પ્રમાણ_મોડ_સેટ")) return 1;
    if (token_matches(parser, name, "praman_set_mode")) return 1;
    if (token_matches(parser, name, "praman_mode_set")) return 1;

    if (token_matches(parser, name, "છેદ_તપાસ_શરૂ")) return 1;
    if (token_matches(parser, name, "race_detector_init")) return 1;
    if (token_matches(parser, name, "chhed_tapas_sharu")) return 1;
    if (token_matches(parser, name, "છેદ_એક્સેસ_નોંધણી")) return 1;
    if (token_matches(parser, name, "race_record_access")) return 1;
    if (token_matches(parser, name, "chhed_access_nondhani")) return 1;
    if (token_matches(parser, name, "છેદ_તાળું_મેળવો")) return 1;
    if (token_matches(parser, name, "race_lock_acquire")) return 1;
    if (token_matches(parser, name, "chhed_talu_melvo")) return 1;
    if (token_matches(parser, name, "છેદ_તાળું_છોડો")) return 1;
    if (token_matches(parser, name, "race_lock_release")) return 1;
    if (token_matches(parser, name, "chhed_talu_chhodo")) return 1;
    if (token_matches(parser, name, "છેદ_ટકરાવ_શોધો")) return 1;
    if (token_matches(parser, name, "race_detect_conflicts")) return 1;
    if (token_matches(parser, name, "chhed_takrav_shodho")) return 1;
    if (token_matches(parser, name, "છેદ_ક્રમ_તપાસ")) return 1;
    if (token_matches(parser, name, "race_check_memory_order")) return 1;
    if (token_matches(parser, name, "chhed_kram_tapas")) return 1;

            /* === GujaratiLang v3.6.0: Vepar & Nanu (Khata, Kar GST, Bajar Orderbook & Dastavej PDF) === */
    if (token_matches(parser, name, "ખાતા_ખાતું_બનાવો")) return 1;
    if (token_matches(parser, name, "khata_account_create")) return 1;
    if (token_matches(parser, name, "khata_khatu_banavo")) return 1;
    if (token_matches(parser, name, "ખાતા_નોંધ_પોસ્ટ")) return 1;
    if (token_matches(parser, name, "khata_entry_post")) return 1;
    if (token_matches(parser, name, "khata_nondh_post")) return 1;
    if (token_matches(parser, name, "ખાતા_ખાતું_શિલક")) return 1;
    if (token_matches(parser, name, "khata_account_balance")) return 1;
    if (token_matches(parser, name, "khata_khatu_shilak")) return 1;
    if (token_matches(parser, name, "ખાતા_કાચું_સરવૈયું")) return 1;
    if (token_matches(parser, name, "khata_trial_balance")) return 1;
    if (token_matches(parser, name, "khata_kachu_sarvaiyu")) return 1;
    if (token_matches(parser, name, "ખાતા_પાકું_સરવૈયું")) return 1;
    if (token_matches(parser, name, "khata_balance_sheet")) return 1;
    if (token_matches(parser, name, "khata_paku_sarvaiyu")) return 1;
    if (token_matches(parser, name, "ખાતા_ચલણ_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "khata_forex_convert")) return 1;
    if (token_matches(parser, name, "khata_chalan_rupantar")) return 1;
    if (token_matches(parser, name, "ખાતા_તપાસ_ચકાસણી")) return 1;
    if (token_matches(parser, name, "khata_audit_verify")) return 1;
    if (token_matches(parser, name, "khata_tapas_chakasani")) return 1;

    if (token_matches(parser, name, "જીએસટી_ગણતરી")) return 1;
    if (token_matches(parser, name, "gst_calculate")) return 1;
    if (token_matches(parser, name, "gst_ganatari")) return 1;
    if (token_matches(parser, name, "જીએસટી_એચએસએન_શોધો")) return 1;
    if (token_matches(parser, name, "gst_hsn_lookup")) return 1;
    if (token_matches(parser, name, "gst_hsn_shodho")) return 1;
    if (token_matches(parser, name, "જીએસટી_ઈઇન્વોઇસ_પેલોડ")) return 1;
    if (token_matches(parser, name, "gst_einvoice_payload")) return 1;
    if (token_matches(parser, name, "જીએસટી_ઊલટો_કર")) return 1;
    if (token_matches(parser, name, "gst_reverse_charge")) return 1;
    if (token_matches(parser, name, "gst_ulto_kar")) return 1;
    if (token_matches(parser, name, "જીએસટી_આઈટીસી_પાત્રતા")) return 1;
    if (token_matches(parser, name, "gst_itc_eligible")) return 1;
    if (token_matches(parser, name, "gst_itc_patrata")) return 1;
    if (token_matches(parser, name, "જીએસટી_ટીડીએસ_કપાત")) return 1;
    if (token_matches(parser, name, "gst_tds_deduct")) return 1;
    if (token_matches(parser, name, "gst_tds_kapat")) return 1;
    if (token_matches(parser, name, "જીએસટી_ચકાસણી_જીએસટીઆઈએન")) return 1;
    if (token_matches(parser, name, "gst_verify_gstin")) return 1;
    if (token_matches(parser, name, "gst_chakasani_gstin")) return 1;

    if (token_matches(parser, name, "ઓર્ડરબુક_બનાવો")) return 1;
    if (token_matches(parser, name, "orderbook_create")) return 1;
    if (token_matches(parser, name, "orderbook_banavo")) return 1;
    if (token_matches(parser, name, "ઓર્ડરબુક_મર્યાદિત_ઓર્ડર")) return 1;
    if (token_matches(parser, name, "orderbook_limit_order")) return 1;
    if (token_matches(parser, name, "orderbook_maryadit_order")) return 1;
    if (token_matches(parser, name, "ઓર્ડરબુક_બજાર_ઓર્ડર")) return 1;
    if (token_matches(parser, name, "orderbook_market_order")) return 1;
    if (token_matches(parser, name, "orderbook_bajar_order")) return 1;
    if (token_matches(parser, name, "ઓર્ડરબુક_મેચ")) return 1;
    if (token_matches(parser, name, "orderbook_match")) return 1;
    if (token_matches(parser, name, "ઓર્ડરબુક_ઊંડાઈ")) return 1;
    if (token_matches(parser, name, "orderbook_depth")) return 1;
    if (token_matches(parser, name, "orderbook_undai")) return 1;
    if (token_matches(parser, name, "ઓર્ડરબુક_સોદા")) return 1;
    if (token_matches(parser, name, "orderbook_trades")) return 1;
    if (token_matches(parser, name, "orderbook_soda")) return 1;

    if (token_matches(parser, name, "પીડીએફ_દસ્તાવેજ_બનાવો")) return 1;
    if (token_matches(parser, name, "pdf_document_create")) return 1;
    if (token_matches(parser, name, "pdf_dastavej_banavo")) return 1;
    if (token_matches(parser, name, "પીડીએફ_પાનું_ઉમેરો")) return 1;
    if (token_matches(parser, name, "pdf_add_page")) return 1;
    if (token_matches(parser, name, "pdf_panu_umero")) return 1;
    if (token_matches(parser, name, "પીડીએફ_લખાણ")) return 1;
    if (token_matches(parser, name, "pdf_draw_text")) return 1;
    if (token_matches(parser, name, "pdf_lakhan")) return 1;
    if (token_matches(parser, name, "પીડીએફ_કોષ્ટક")) return 1;
    if (token_matches(parser, name, "pdf_draw_table")) return 1;
    if (token_matches(parser, name, "pdf_koshthak")) return 1;
    if (token_matches(parser, name, "પીડીએફ_સહી")) return 1;
    if (token_matches(parser, name, "pdf_sign_hash")) return 1;
    if (token_matches(parser, name, "pdf_sahi")) return 1;
    if (token_matches(parser, name, "પીડીએફ_રેન્ડર")) return 1;
    if (token_matches(parser, name, "pdf_save_file")) return 1;
    if (token_matches(parser, name, "pdf_render_bytes")) return 1;

            /* === GujaratiLang v3.5.0: Winsock Async Network, Khel-3D, Gati, Dhwani, Niyantran ECS & Shilp Desktop === */
    if (token_matches(parser, name, "વિન્સોક_સર્વર_શરૂ")) return 1;
    if (token_matches(parser, name, "winsock_server_init")) return 1;
    if (token_matches(parser, name, "winsock_server_sharu")) return 1;
    if (token_matches(parser, name, "વિન્સોક_સર્વર_પોલ")) return 1;
    if (token_matches(parser, name, "winsock_server_poll")) return 1;
    if (token_matches(parser, name, "winsock_server_pol")) return 1;
    if (token_matches(parser, name, "વિન્સોક_સર્વર_સ્વીકારો")) return 1;
    if (token_matches(parser, name, "winsock_server_accept")) return 1;
    if (token_matches(parser, name, "winsock_server_svikaro")) return 1;
    if (token_matches(parser, name, "વિન્સોક_ક્લાયન્ટ_મેળવો")) return 1;
    if (token_matches(parser, name, "winsock_client_recv")) return 1;
    if (token_matches(parser, name, "winsock_client_melvo")) return 1;
    if (token_matches(parser, name, "વિન્સોક_ક્લાયન્ટ_મોકલો")) return 1;
    if (token_matches(parser, name, "winsock_client_send")) return 1;
    if (token_matches(parser, name, "winsock_client_moklo")) return 1;
    if (token_matches(parser, name, "વિન્સોક_સર્વર_બંધ")) return 1;
    if (token_matches(parser, name, "winsock_server_close")) return 1;
    if (token_matches(parser, name, "winsock_server_bandh")) return 1;

    if (token_matches(parser, name, "ખેલ૩ડી_દ્રશ્ય_બનાવો")) return 1;
    if (token_matches(parser, name, "khel3d_scene_create")) return 1;
    if (token_matches(parser, name, "khel3d_drashya_banavo")) return 1;
    if (token_matches(parser, name, "ખેલ૩ડી_મેશ_બનાવો")) return 1;
    if (token_matches(parser, name, "khel3d_mesh_create")) return 1;
    if (token_matches(parser, name, "khel3d_mesh_banavo")) return 1;
    if (token_matches(parser, name, "ખેલ૩ડી_કેમેરા_સેટ")) return 1;
    if (token_matches(parser, name, "khel3d_camera_set")) return 1;
    if (token_matches(parser, name, "ખેલ૩ડી_નોડ_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "khel3d_node_transform")) return 1;
    if (token_matches(parser, name, "khel3d_node_rupantar")) return 1;
    if (token_matches(parser, name, "ખેલ૩ડી_રેન્ડર_વાયરફ્રેમ")) return 1;
    if (token_matches(parser, name, "khel3d_render_wireframe")) return 1;

    if (token_matches(parser, name, "ગતિ_વિશ્વ_બનાવો")) return 1;
    if (token_matches(parser, name, "gati_world_create")) return 1;
    if (token_matches(parser, name, "gati_vishva_banavo")) return 1;
    if (token_matches(parser, name, "ગતિ_બોડી_ઉમેરો")) return 1;
    if (token_matches(parser, name, "gati_body_add")) return 1;
    if (token_matches(parser, name, "gati_body_umero")) return 1;
    if (token_matches(parser, name, "ગતિ_સ્ટેપ")) return 1;
    if (token_matches(parser, name, "gati_step")) return 1;
    if (token_matches(parser, name, "ગતિ_ટકરાવ_તપાસ")) return 1;
    if (token_matches(parser, name, "gati_collide_aabb")) return 1;
    if (token_matches(parser, name, "gati_takrav_tapas")) return 1;
    if (token_matches(parser, name, "ગતિ_રેકાસ્ટ")) return 1;
    if (token_matches(parser, name, "gati_raycast")) return 1;

    if (token_matches(parser, name, "ધ્વનિ_શરૂ")) return 1;
    if (token_matches(parser, name, "dhwani_engine_init")) return 1;
    if (token_matches(parser, name, "dhwani_sharu")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_સુર_બનાવો")) return 1;
    if (token_matches(parser, name, "dhwani_tone_generate")) return 1;
    if (token_matches(parser, name, "dhwani_sur_banavo")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_સ્થાનિક_સેટ")) return 1;
    if (token_matches(parser, name, "dhwani_spatial_position")) return 1;
    if (token_matches(parser, name, "dhwani_sthanik_set")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_રીવર્બ_લાગુ")) return 1;
    if (token_matches(parser, name, "dhwani_reverb_apply")) return 1;
    if (token_matches(parser, name, "dhwani_reverb_lagu")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_ટ્રેક_મિશ્રણ")) return 1;
    if (token_matches(parser, name, "dhwani_mix_tracks")) return 1;
    if (token_matches(parser, name, "dhwani_track_mishran")) return 1;

    if (token_matches(parser, name, "ઈસીએસ_વિશ્વ_બનાવો")) return 1;
    if (token_matches(parser, name, "ecs_world_create")) return 1;
    if (token_matches(parser, name, "ecs_vishva_banavo")) return 1;
    if (token_matches(parser, name, "ઈસીએસ_એન્ટિટી_બનાવો")) return 1;
    if (token_matches(parser, name, "ecs_entity_spawn")) return 1;
    if (token_matches(parser, name, "ecs_entity_banavo")) return 1;
    if (token_matches(parser, name, "ઈસીએસ_શોધ")) return 1;
    if (token_matches(parser, name, "ecs_query")) return 1;
    if (token_matches(parser, name, "ecs_shodh")) return 1;
    if (token_matches(parser, name, "ઈસીએસ_સિસ્ટમ_નોંધણી")) return 1;
    if (token_matches(parser, name, "ecs_system_register")) return 1;
    if (token_matches(parser, name, "ecs_system_nondhani")) return 1;
    if (token_matches(parser, name, "જીયુઆઈ_બારી_બનાવો")) return 1;
    if (token_matches(parser, name, "gui_window_create")) return 1;
    if (token_matches(parser, name, "gui_bari_banavo")) return 1;

            /* === GujaratiLang v3.4.0: Maha-Sankhya (Columnar, MapReduce, Gorilla & ETL) === */
    if (token_matches(parser, name, "સ્તંભ_કોષ્ટક_બનાવો")) return 1;
    if (token_matches(parser, name, "columnar_table_create")) return 1;
    if (token_matches(parser, name, "stambha_table_create")) return 1;
    if (token_matches(parser, name, "સ્તંભ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "columnar_append")) return 1;
    if (token_matches(parser, name, "stambha_append")) return 1;
    if (token_matches(parser, name, "સ્તંભ_આરએલઈ_એન્કોડ")) return 1;
    if (token_matches(parser, name, "columnar_rle_encode")) return 1;
    if (token_matches(parser, name, "stambha_rle_encode")) return 1;
    if (token_matches(parser, name, "સ્તંભ_આરએલઈ_ડીકોડ")) return 1;
    if (token_matches(parser, name, "columnar_rle_decode")) return 1;
    if (token_matches(parser, name, "stambha_rle_decode")) return 1;
    if (token_matches(parser, name, "સ્તંભ_શબ્દકોશ_એન્કોડ")) return 1;
    if (token_matches(parser, name, "columnar_dict_encode")) return 1;
    if (token_matches(parser, name, "stambha_dict_encode")) return 1;
    if (token_matches(parser, name, "સ્તંભ_શબ્દકોશ_ડીકોડ")) return 1;
    if (token_matches(parser, name, "columnar_dict_decode")) return 1;
    if (token_matches(parser, name, "stambha_dict_decode")) return 1;
    if (token_matches(parser, name, "સ્તંભ_ટુકડો")) return 1;
    if (token_matches(parser, name, "columnar_slice")) return 1;
    if (token_matches(parser, name, "stambha_slice")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_શરૂ")) return 1;
    if (token_matches(parser, name, "mapreduce_init")) return 1;
    if (token_matches(parser, name, "vistar_init")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_મેપ")) return 1;
    if (token_matches(parser, name, "mapreduce_map")) return 1;
    if (token_matches(parser, name, "vistar_map")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_શફલ")) return 1;
    if (token_matches(parser, name, "mapreduce_shuffle")) return 1;
    if (token_matches(parser, name, "vistar_shuffle")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_રીડ્યુસ")) return 1;
    if (token_matches(parser, name, "mapreduce_reduce")) return 1;
    if (token_matches(parser, name, "vistar_reduce")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_સોર્ટ")) return 1;
    if (token_matches(parser, name, "mapreduce_external_sort")) return 1;
    if (token_matches(parser, name, "vistar_external_sort")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_ડીએજી_ઓપ્ટિમાઈઝ")) return 1;
    if (token_matches(parser, name, "mapreduce_dag_optimize")) return 1;
    if (token_matches(parser, name, "vistar_dag_optimize")) return 1;
    if (token_matches(parser, name, "વિસ્તાર_પરિણામ")) return 1;
    if (token_matches(parser, name, "mapreduce_results")) return 1;
    if (token_matches(parser, name, "vistar_results")) return 1;
    if (token_matches(parser, name, "ગણ_ગોરિલા_સંકોચન")) return 1;
    if (token_matches(parser, name, "gorilla_compress_floats")) return 1;
    if (token_matches(parser, name, "gana_gorilla_compress")) return 1;
    if (token_matches(parser, name, "ગણ_ગોરિલા_વિસ્તરણ")) return 1;
    if (token_matches(parser, name, "gorilla_decompress_floats")) return 1;
    if (token_matches(parser, name, "gana_gorilla_decompress")) return 1;
    if (token_matches(parser, name, "ગણ_ડેલ્ટા_સમય")) return 1;
    if (token_matches(parser, name, "timeseries_delta_timestamps")) return 1;
    if (token_matches(parser, name, "gana_delta_timestamps")) return 1;
    if (token_matches(parser, name, "ગણ_રોલઅપ")) return 1;
    if (token_matches(parser, name, "timeseries_rollup")) return 1;
    if (token_matches(parser, name, "gana_rollup")) return 1;
    if (token_matches(parser, name, "ગણ_ઇએમએ")) return 1;
    if (token_matches(parser, name, "timeseries_ema")) return 1;
    if (token_matches(parser, name, "gana_ema")) return 1;
    if (token_matches(parser, name, "ગણ_અસંગતતા_શોધ")) return 1;
    if (token_matches(parser, name, "timeseries_anomaly_detect")) return 1;
    if (token_matches(parser, name, "gana_anomaly_detect")) return 1;
    if (token_matches(parser, name, "ઈટીએલ_પાઇપલાઇન_બનાવો")) return 1;
    if (token_matches(parser, name, "etl_pipeline_create")) return 1;
    if (token_matches(parser, name, "etl_pipe_create")) return 1;
    if (token_matches(parser, name, "ઈટીએલ_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "etl_transform")) return 1;
    if (token_matches(parser, name, "etl_transformation")) return 1;
    if (token_matches(parser, name, "ઈટીએલ_સ્કીમા_ચકાસો")) return 1;
    if (token_matches(parser, name, "etl_schema_validate")) return 1;
    if (token_matches(parser, name, "etl_schema_check")) return 1;
    if (token_matches(parser, name, "ઈટીએલ_ડેડલેટર_ઉમેરો")) return 1;
    if (token_matches(parser, name, "etl_dead_letter_push")) return 1;
    if (token_matches(parser, name, "etl_dead_letter_add")) return 1;
    if (token_matches(parser, name, "ઈટીએલ_ડેડલેટર_ખાલી")) return 1;
    if (token_matches(parser, name, "etl_dead_letter_drain")) return 1;
    if (token_matches(parser, name, "etl_dead_letter_get")) return 1;
    if (token_matches(parser, name, "ઈટીએલ_બેચ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "etl_ingest_batch")) return 1;
    if (token_matches(parser, name, "etl_batch_ingest")) return 1;
            /* === GujaratiLang v3.3.0: Chetana, Chitra, Sanchay & Nyay === */
    if (token_matches(parser, name, "એલએલએમ_શરૂ")) return 1;
    if (token_matches(parser, name, "llm_init")) return 1;
    if (token_matches(parser, name, "llm_sharu")) return 1;
    if (token_matches(parser, name, "એલએલએમ_બનાવો")) return 1;
    if (token_matches(parser, name, "llm_generate")) return 1;
    if (token_matches(parser, name, "llm_banavo")) return 1;
    if (token_matches(parser, name, "એલએલએમ_ટોકન")) return 1;
    if (token_matches(parser, name, "llm_tokenize")) return 1;
    if (token_matches(parser, name, "llm_token")) return 1;
    if (token_matches(parser, name, "એલએલએમ_સંવાદ")) return 1;
    if (token_matches(parser, name, "llm_chat")) return 1;
    if (token_matches(parser, name, "llm_samvad")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_ચિત્ર_લોડ")) return 1;
    if (token_matches(parser, name, "vision_load_image")) return 1;
    if (token_matches(parser, name, "drishti_chitra_load")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_વર્ણન")) return 1;
    if (token_matches(parser, name, "vision_describe")) return 1;
    if (token_matches(parser, name, "drishti_varnan")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_ઓસીઆર")) return 1;
    if (token_matches(parser, name, "vision_ocr")) return 1;
    if (token_matches(parser, name, "drishti_ocr")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_આસ્કી_રેન્ડર")) return 1;
    if (token_matches(parser, name, "vision_render_ascii")) return 1;
    if (token_matches(parser, name, "drishti_ascii_render")) return 1;
    if (token_matches(parser, name, "રાગ_એમ્બેડ")) return 1;
    if (token_matches(parser, name, "rag_embed_text")) return 1;
    if (token_matches(parser, name, "rag_embed")) return 1;
    if (token_matches(parser, name, "રાગ_સમાનતા")) return 1;
    if (token_matches(parser, name, "rag_cosine_similarity")) return 1;
    if (token_matches(parser, name, "rag_samanata")) return 1;
    if (token_matches(parser, name, "રાગ_ટુકડા")) return 1;
    if (token_matches(parser, name, "rag_chunk_text")) return 1;
    if (token_matches(parser, name, "rag_tukda")) return 1;
    if (token_matches(parser, name, "રાગ_શોધ")) return 1;
    if (token_matches(parser, name, "rag_search")) return 1;
    if (token_matches(parser, name, "rag_shodh")) return 1;
    if (token_matches(parser, name, "કરાર_અમલ")) return 1;
    if (token_matches(parser, name, "contract_deploy")) return 1;
    if (token_matches(parser, name, "karar_amal")) return 1;
    if (token_matches(parser, name, "કરાર_કોલ")) return 1;
    if (token_matches(parser, name, "contract_call")) return 1;
    if (token_matches(parser, name, "karar_call")) return 1;
    if (token_matches(parser, name, "કરાર_સ્થિતિ_મેળવો")) return 1;
    if (token_matches(parser, name, "contract_state_get")) return 1;
    if (token_matches(parser, name, "karar_sthiti_melvo")) return 1;
    if (token_matches(parser, name, "કરાર_સ્થિતિ_સેટ")) return 1;
    if (token_matches(parser, name, "contract_state_set")) return 1;
    if (token_matches(parser, name, "karar_sthiti_set")) return 1;
    if (token_matches(parser, name, "એમએમઆર_ઉમેરો")) return 1;
    if (token_matches(parser, name, "mmr_append")) return 1;
    if (token_matches(parser, name, "mmr_umero")) return 1;
    if (token_matches(parser, name, "એમએમઆર_મૂળ")) return 1;
    if (token_matches(parser, name, "mmr_root")) return 1;
    if (token_matches(parser, name, "mmr_mool")) return 1;
    if (token_matches(parser, name, "એમએમઆર_સાબિતી")) return 1;
    if (token_matches(parser, name, "mmr_proof")) return 1;
    if (token_matches(parser, name, "mmr_sabiti")) return 1;
    if (token_matches(parser, name, "એમએમઆર_ચકાસો")) return 1;
    if (token_matches(parser, name, "mmr_verify")) return 1;
    if (token_matches(parser, name, "mmr_chakaso")) return 1;
    if (token_matches(parser, name, "ડીએચટી_નોડ_શરૂ")) return 1;
    if (token_matches(parser, name, "dht_node_init")) return 1;
    if (token_matches(parser, name, "dht_node_sharu")) return 1;
    if (token_matches(parser, name, "ડીએચટી_સંગ્રહ")) return 1;
    if (token_matches(parser, name, "dht_store")) return 1;
    if (token_matches(parser, name, "dht_sangrah")) return 1;
    if (token_matches(parser, name, "ડીએચટી_શોધો")) return 1;
    if (token_matches(parser, name, "dht_find_value")) return 1;
    if (token_matches(parser, name, "dht_shodho")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_હોમોમોર્ફિક_સરવાળો")) return 1;
    if (token_matches(parser, name, "crypto_paillier_add")) return 1;
    if (token_matches(parser, name, "crypto_homomorphic_sarvado")) return 1;
            /* === GujaratiLang v3.2.0: Rakshak (Systems, Win32 FFI & Antivirus) === */
    if (token_matches(parser, name, "એફએફઆઈ_લાઈબ્રેરી_લોડ")) return 1;
    if (token_matches(parser, name, "ffi_load_library")) return 1;
    if (token_matches(parser, name, "ffi_library_load")) return 1;
    if (token_matches(parser, name, "એફએફઆઈ_ફંક્શન_મેળવો")) return 1;
    if (token_matches(parser, name, "ffi_get_proc")) return 1;
    if (token_matches(parser, name, "ffi_proc_melvo")) return 1;
    if (token_matches(parser, name, "એફએફઆઈ_કોલ")) return 1;
    if (token_matches(parser, name, "ffi_call")) return 1;
    if (token_matches(parser, name, "એફએફઆઈ_કર્નલ૩૨")) return 1;
    if (token_matches(parser, name, "ffi_kernel32")) return 1;
    if (token_matches(parser, name, "એફએફઆઈ_એડવાપી૩૨")) return 1;
    if (token_matches(parser, name, "ffi_advapi32")) return 1;
    if (token_matches(parser, name, "બફર_ફાળવો")) return 1;
    if (token_matches(parser, name, "buffer_alloc")) return 1;
    if (token_matches(parser, name, "buffer_phadvo")) return 1;
    if (token_matches(parser, name, "બફર_ફાઇલ_વાંચો")) return 1;
    if (token_matches(parser, name, "buffer_from_file")) return 1;
    if (token_matches(parser, name, "buffer_file_vancho")) return 1;
    if (token_matches(parser, name, "સ્ટ્રક્ટ_અનપેક")) return 1;
    if (token_matches(parser, name, "struct_unpack")) return 1;
    if (token_matches(parser, name, "પીઈ_હેડર_વાંચો")) return 1;
    if (token_matches(parser, name, "pe_parse_headers")) return 1;
    if (token_matches(parser, name, "pe_header_vancho")) return 1;
    if (token_matches(parser, name, "બીટ_એન્ડ")) return 1;
    if (token_matches(parser, name, "bit_and")) return 1;
    if (token_matches(parser, name, "બીટ_ઓર")) return 1;
    if (token_matches(parser, name, "bit_or")) return 1;
    if (token_matches(parser, name, "બીટ_એક્સઓર")) return 1;
    if (token_matches(parser, name, "bit_xor")) return 1;
    if (token_matches(parser, name, "બીટ_ડાબે")) return 1;
    if (token_matches(parser, name, "bit_lshift")) return 1;
    if (token_matches(parser, name, "બીટ_જમણે")) return 1;
    if (token_matches(parser, name, "bit_rshift")) return 1;
    if (token_matches(parser, name, "બીટ_નોટ")) return 1;
    if (token_matches(parser, name, "bit_not")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_એસએચએ૨૫૬")) return 1;
    if (token_matches(parser, name, "crypto_sha256")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_એમડી૫")) return 1;
    if (token_matches(parser, name, "crypto_md5")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_એન્ટ્રોપી")) return 1;
    if (token_matches(parser, name, "crypto_entropy")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_પીઈ_એન્ટ્રોપી")) return 1;
    if (token_matches(parser, name, "crypto_pe_section_entropy")) return 1;
    if (token_matches(parser, name, "crypto_pe_entropy")) return 1;
    if (token_matches(parser, name, "વોચર_શરૂ")) return 1;
    if (token_matches(parser, name, "watcher_init")) return 1;
    if (token_matches(parser, name, "watcher_sharu")) return 1;
    if (token_matches(parser, name, "વોચર_મેળવો")) return 1;
    if (token_matches(parser, name, "watcher_poll")) return 1;
    if (token_matches(parser, name, "watcher_melvo")) return 1;
    if (token_matches(parser, name, "વોચર_ઘટના_પ્રકાર")) return 1;
    if (token_matches(parser, name, "watcher_event_type")) return 1;
    if (token_matches(parser, name, "watcher_event_prakar")) return 1;
    if (token_matches(parser, name, "વોચર_કોલબેક")) return 1;
    if (token_matches(parser, name, "watcher_on_change")) return 1;
    if (token_matches(parser, name, "watcher_callback")) return 1;
    if (token_matches(parser, name, "થ્રેડ_પૂલ_બનાવો")) return 1;
    if (token_matches(parser, name, "thread_pool_create")) return 1;
    if (token_matches(parser, name, "thread_pool_banavo")) return 1;
    if (token_matches(parser, name, "થ્રેડ_પૂલ_કાર્ય")) return 1;
    if (token_matches(parser, name, "thread_pool_dispatch")) return 1;
    if (token_matches(parser, name, "thread_pool_karya")) return 1;
    if (token_matches(parser, name, "થ્રેડ_પૂલ_રાહ")) return 1;
    if (token_matches(parser, name, "thread_pool_wait")) return 1;
    if (token_matches(parser, name, "thread_pool_rah")) return 1;
    if (token_matches(parser, name, "થ્રેડ_પૂલ_પરિણામ")) return 1;
    if (token_matches(parser, name, "thread_pool_results")) return 1;
    if (token_matches(parser, name, "thread_pool_parinam")) return 1;
    if (token_matches(parser, name, "સિસ્ટમ_પ્રક્રિયા_યાદી")) return 1;
    if (token_matches(parser, name, "system_list_processes")) return 1;
    if (token_matches(parser, name, "system_prakriya_yadi")) return 1;
    if (token_matches(parser, name, "સિસ્ટમ_પ્રક્રિયા_કમાન્ડ")) return 1;
    if (token_matches(parser, name, "system_get_process_cmdline")) return 1;
    if (token_matches(parser, name, "system_prakriya_command")) return 1;
    if (token_matches(parser, name, "સિસ્ટમ_પ્રક્રિયા_બંધ")) return 1;
    if (token_matches(parser, name, "system_terminate_process")) return 1;
    if (token_matches(parser, name, "system_prakriya_bandh")) return 1;
            /* === GujaratiLang v3.1.0: Parikshan & Sanchalan (Observability, eBPF & MicroVMs) === */
    if (token_matches(parser, name, "દ્રષ્ટિ_ટ્રેસ_શરૂ")) return 1;
    if (token_matches(parser, name, "drishti_trace_start")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_સ્પાન_અંત")) return 1;
    if (token_matches(parser, name, "drishti_span_end")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_ટેગ")) return 1;
    if (token_matches(parser, name, "drishti_span_tag")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_હેડર")) return 1;
    if (token_matches(parser, name, "drishti_trace_headers")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_કાઉન્ટર")) return 1;
    if (token_matches(parser, name, "drishti_metric_counter")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_ગેજ")) return 1;
    if (token_matches(parser, name, "drishti_metric_gauge")) return 1;
    if (token_matches(parser, name, "દ્રષ્ટિ_નિકાસ")) return 1;
    if (token_matches(parser, name, "drishti_otlp_export")) return 1;

    if (token_matches(parser, name, "કવચ_સોકેટ_ફિલ્ટર")) return 1;
    if (token_matches(parser, name, "kavach_sock_filter")) return 1;
    if (token_matches(parser, name, "કવચ_સેકકોમ્પ")) return 1;
    if (token_matches(parser, name, "kavach_seccomp_policy")) return 1;
    if (token_matches(parser, name, "કવચ_રિંગબફર")) return 1;
    if (token_matches(parser, name, "kavach_ringbuf_poll")) return 1;
    if (token_matches(parser, name, "કવચ_નેટવર્ક_પ્રવાહ")) return 1;
    if (token_matches(parser, name, "kavach_net_flow")) return 1;
    if (token_matches(parser, name, "કવચ_મેમરી_રક્ષક")) return 1;
    if (token_matches(parser, name, "kavach_mem_guard")) return 1;
    if (token_matches(parser, name, "કવચ_વિસંગતતા")) return 1;
    if (token_matches(parser, name, "kavach_anomaly_rule")) return 1;

    if (token_matches(parser, name, "પવન_વીએમ_શરૂ")) return 1;
    if (token_matches(parser, name, "pavan_vm_init")) return 1;
    if (token_matches(parser, name, "પવન_વીએમ_બૂટ")) return 1;
    if (token_matches(parser, name, "pavan_vm_boot")) return 1;
    if (token_matches(parser, name, "પવન_મર્યાદા")) return 1;
    if (token_matches(parser, name, "pavan_cgroup_limit")) return 1;
    if (token_matches(parser, name, "પવન_ડિસ્ક")) return 1;
    if (token_matches(parser, name, "pavan_virtio_disk")) return 1;
    if (token_matches(parser, name, "પવન_નેટવર્ક")) return 1;
    if (token_matches(parser, name, "pavan_tap_bridge")) return 1;
    if (token_matches(parser, name, "પવન_સ્નેપશોટ")) return 1;
    if (token_matches(parser, name, "pavan_vm_checkpoint")) return 1;
    if (token_matches(parser, name, "પવન_પુનઃપ્રાપ્તિ")) return 1;
    if (token_matches(parser, name, "pavan_vm_resume")) return 1;

    if (token_matches(parser, name, "અનુદાન_ડીએનએસ")) return 1;
    if (token_matches(parser, name, "anudan_dns_resolve")) return 1;
    if (token_matches(parser, name, "અનુદાન_તપાસ")) return 1;
    if (token_matches(parser, name, "anudan_health_probe")) return 1;
    if (token_matches(parser, name, "અનુદાન_સર્ટિફિકેટ")) return 1;
    if (token_matches(parser, name, "anudan_tls_acme")) return 1;
    if (token_matches(parser, name, "અનુદાન_માર્ગ")) return 1;
    if (token_matches(parser, name, "anudan_mesh_route")) return 1;
    if (token_matches(parser, name, "અનુદાન_સર્કિટ_બ્રેકર")) return 1;
    if (token_matches(parser, name, "anudan_circuit_breaker")) return 1;
    if (token_matches(parser, name, "અનુદાન_દર_મર્યાદા")) return 1;
    if (token_matches(parser, name, "anudan_token_bucket")) return 1;

            /* === GujaratiLang v3.0.0: The Grand Sovereign Cloud & Distributed Quantum Engine === */
            /* Pillar 1: Sovereign Cloud & Serverless Edge Engine */
    if (token_matches(parser, name, "ક્લાઉડ_એજ_શરૂ")) return 1;
    if (token_matches(parser, name, "cloud_edge_init")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_એજ_રૂટ")) return 1;
    if (token_matches(parser, name, "cloud_edge_route")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_એજ_કેવી")) return 1;
    if (token_matches(parser, name, "cloud_edge_kv")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_કાર્યકર")) return 1;
    if (token_matches(parser, name, "cloud_worker_spawn")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_સેન્ડબોક્સ")) return 1;
    if (token_matches(parser, name, "cloud_wasi_sandbox")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_કેશ")) return 1;
    if (token_matches(parser, name, "cloud_edge_cache")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_હેડર્સ")) return 1;
    if (token_matches(parser, name, "cloud_edge_headers")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_ભાડુઆત")) return 1;
    if (token_matches(parser, name, "cloud_tenant_isolate")) return 1;
    if (token_matches(parser, name, "ક્લાઉડ_મેટ્રિક્સ")) return 1;
    if (token_matches(parser, name, "cloud_metrics_export")) return 1;

            /* Pillar 2: Zero-Knowledge & Post-Quantum Cryptography */
    if (token_matches(parser, name, "ઝેડકે_પ્રૂફ")) return 1;
    if (token_matches(parser, name, "zk_snark_prove")) return 1;
    if (token_matches(parser, name, "ઝેડકે_ચકાસણી")) return 1;
    if (token_matches(parser, name, "zk_snark_verify")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_કાયબર_કી")) return 1;
    if (token_matches(parser, name, "pqc_kyber_keypair")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_કાયબર_એન્કેપ્સ")) return 1;
    if (token_matches(parser, name, "pqc_kyber_encapsulate")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_કાયબર_ડિકેપ્સ")) return 1;
    if (token_matches(parser, name, "pqc_kyber_decapsulate")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_દિલીથિયમ_સહી")) return 1;
    if (token_matches(parser, name, "pqc_dilithium_sign")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_દિલીથિયમ_ચકાસણી")) return 1;
    if (token_matches(parser, name, "pqc_dilithium_verify")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_વીઆરએફ")) return 1;
    if (token_matches(parser, name, "crypto_vrf_generate")) return 1;
    if (token_matches(parser, name, "ક્રિપ્ટો_થ્રેશોલ્ડ_બીએલએસ")) return 1;
    if (token_matches(parser, name, "crypto_threshold_bls")) return 1;

            /* Pillar 3: Swaroop Distributed Green Actor Runtime */
    if (token_matches(parser, name, "સ્વરૂપ_અભિનેતા_બનાવો")) return 1;
    if (token_matches(parser, name, "swaroop_actor_create")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_મોકલો")) return 1;
    if (token_matches(parser, name, "swaroop_actor_send")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_નિરીક્ષક")) return 1;
    if (token_matches(parser, name, "swaroop_supervisor")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_નિરીક્ષણ")) return 1;
    if (token_matches(parser, name, "swaroop_actor_monitor")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_જોડાણ")) return 1;
    if (token_matches(parser, name, "swaroop_actor_link")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_હોટ_રીલોડ")) return 1;
    if (token_matches(parser, name, "swaroop_hot_reload")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_મેઈલબોક્સ_પ્રાથમિકતા")) return 1;
    if (token_matches(parser, name, "swaroop_mailbox_priority")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_નોંધણી")) return 1;
    if (token_matches(parser, name, "swaroop_registry_bind")) return 1;
    if (token_matches(parser, name, "સ્વરૂપ_શોધો")) return 1;
    if (token_matches(parser, name, "swaroop_registry_lookup")) return 1;

            /* Pillar 4: Autonomous Self-Healing Raft Consensus Clusters */
    if (token_matches(parser, name, "રાફ્ટ_ક્લસ્ટર_શરૂ")) return 1;
    if (token_matches(parser, name, "raft_cluster_init")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_ચૂંટણી_સમય")) return 1;
    if (token_matches(parser, name, "raft_election_timeout")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_લોગ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "raft_log_append")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_રાજ્ય_લાગુ")) return 1;
    if (token_matches(parser, name, "raft_state_machine_apply")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_લોગ_સંક્ષિપ્ત")) return 1;
    if (token_matches(parser, name, "raft_log_compact")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_સ્નેપશોટ_પુનઃપ્રાપ્તિ")) return 1;
    if (token_matches(parser, name, "raft_snapshot_restore")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_સંયુક્ત_સહમતિ")) return 1;
    if (token_matches(parser, name, "raft_joint_consensus")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_વિભાજન_રક્ષણ")) return 1;
    if (token_matches(parser, name, "raft_split_brain_guard")) return 1;
    if (token_matches(parser, name, "રાફ્ટ_ફેડરેશન")) return 1;
    if (token_matches(parser, name, "raft_cross_region_federate")) return 1;

            /* Pillar 5: Sovereign Architecture & Universal Engine */
    if (token_matches(parser, name, "સ્વતંત્ર_એજન્ટ_ટોળું")) return 1;
    if (token_matches(parser, name, "sovereign_agent_swarm")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_કાર્ય_વિભાજન")) return 1;
    if (token_matches(parser, name, "sovereign_task_decompose")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_પાયથોન_સેતુ")) return 1;
    if (token_matches(parser, name, "sovereign_python_bridge")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_રસ્ટ_સેતુ")) return 1;
    if (token_matches(parser, name, "sovereign_rust_ffi")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_બાઇટકોડ_ચકાસો")) return 1;
    if (token_matches(parser, name, "sovereign_bytecode_verify")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_એમસીયુ_પ્રોફાઇલ")) return 1;
    if (token_matches(parser, name, "sovereign_mcu_profile")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_રીપ્લે_ડિબગ")) return 1;
    if (token_matches(parser, name, "sovereign_replay_debugger")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_ઓડિટ_પાલન")) return 1;
    if (token_matches(parser, name, "sovereign_audit_compliance")) return 1;
    if (token_matches(parser, name, "સ્વતંત્ર_એલટીએસ_ખાતરી")) return 1;
    if (token_matches(parser, name, "sovereign_lts_guarantee")) return 1;

    return 0;
}


static int is_builtin_v39(Parser *parser, Token name)
{
    /* === GujaratiLang v4.0.0: Bhuvan & Setu (DTN, Mesh, IPFS & DID/VC) === */
    /* Pillar 1: Bhuvan (ભુવન) Delay-Tolerant Networking */
    if (token_matches(parser, name, "dtn_bundle_create")) return 1;
    if (token_matches(parser, name, "dtn_bundle_bnavo")) return 1;
    if (token_matches(parser, name, "ડીટીએન_બંડલ_બનાવો")) return 1;
    if (token_matches(parser, name, "dtn_bundle_serialize")) return 1;
    if (token_matches(parser, name, "dtn_bundle_kramit")) return 1;
    if (token_matches(parser, name, "ડીટીએન_બંડલ_ક્રમિત")) return 1;
    if (token_matches(parser, name, "dtn_bundle_parse")) return 1;
    if (token_matches(parser, name, "dtn_bundle_vancho")) return 1;
    if (token_matches(parser, name, "ડીટીએન_બંડલ_વાંચો")) return 1;
    if (token_matches(parser, name, "dtn_store_forward")) return 1;
    if (token_matches(parser, name, "dtn_sangrah_aagal")) return 1;
    if (token_matches(parser, name, "ડીટીએન_સંગ્રહ_આગળ")) return 1;
    if (token_matches(parser, name, "dtn_custody_accept")) return 1;
    if (token_matches(parser, name, "dtn_hastantaran_swikar")) return 1;
    if (token_matches(parser, name, "ડીટીએન_હસ્તાંતરણ_સ્વીકાર")) return 1;
    if (token_matches(parser, name, "dtn_contact_plan_add")) return 1;
    if (token_matches(parser, name, "dtn_sampark_yojana")) return 1;
    if (token_matches(parser, name, "ડીટીએન_સંપર્ક_યોજના")) return 1;
    if (token_matches(parser, name, "dtn_bundle_route_next")) return 1;
    if (token_matches(parser, name, "dtn_marga_shodho")) return 1;
    if (token_matches(parser, name, "ડીટીએન_માર્ગ_શોધો")) return 1;

    /* Pillar 2: Mesh (મેશ) LoRaWAN & BLE Sub-GHz Mesh Routing */
    if (token_matches(parser, name, "mesh_node_init")) return 1;
    if (token_matches(parser, name, "mesh_node_saruaat")) return 1;
    if (token_matches(parser, name, "મેશ_નોડ_શરૂઆત")) return 1;
    if (token_matches(parser, name, "mesh_packet_send")) return 1;
    if (token_matches(parser, name, "mesh_packet_moklo")) return 1;
    if (token_matches(parser, name, "મેશ_પેકેટ_મોકલો")) return 1;
    if (token_matches(parser, name, "mesh_packet_route_forward")) return 1;
    if (token_matches(parser, name, "mesh_packet_aagal_moklo")) return 1;
    if (token_matches(parser, name, "મેશ_પેકેટ_આગળ_મોકલો")) return 1;
    if (token_matches(parser, name, "mesh_peer_heartbeat")) return 1;
    if (token_matches(parser, name, "mesh_peer_dhabkaro")) return 1;
    if (token_matches(parser, name, "મેશ_પીઅર_ધબકારો")) return 1;
    if (token_matches(parser, name, "mesh_routing_table_get")) return 1;
    if (token_matches(parser, name, "mesh_marga_takhta")) return 1;
    if (token_matches(parser, name, "મેશ_માર્ગ_તખ્તા")) return 1;
    if (token_matches(parser, name, "mesh_packet_encrypt")) return 1;
    if (token_matches(parser, name, "mesh_packet_gupt")) return 1;
    if (token_matches(parser, name, "મેશ_પેકેટ_ગુપ્ત")) return 1;
    if (token_matches(parser, name, "mesh_packet_decrypt")) return 1;
    if (token_matches(parser, name, "mesh_packet_spasht")) return 1;
    if (token_matches(parser, name, "મેશ_પેકેટ_સ્પષ્ટ")) return 1;

    /* Pillar 3: Sanchay (સંચય) IPFS UnixFS & Content Addressing */
    if (token_matches(parser, name, "ipfs_cid_generate")) return 1;
    if (token_matches(parser, name, "ipfs_cid_bnavo")) return 1;
    if (token_matches(parser, name, "આઈપીએફએસ_સીઆઈડી_બનાવો")) return 1;
    if (token_matches(parser, name, "ipfs_dag_node_create")) return 1;
    if (token_matches(parser, name, "ipfs_dag_nod_bnavo")) return 1;
    if (token_matches(parser, name, "આઈપીએફએસ_ડેગ_નોડ_બનાવો")) return 1;
    if (token_matches(parser, name, "ipfs_unixfs_chunk")) return 1;
    if (token_matches(parser, name, "ipfs_unixfs_tukda")) return 1;
    if (token_matches(parser, name, "આઈપીએફએસ_યુનિક્સએફએસ_ટુકડા")) return 1;
    if (token_matches(parser, name, "ipfs_block_verify")) return 1;
    if (token_matches(parser, name, "ipfs_block_chakasani")) return 1;
    if (token_matches(parser, name, "આઈપીએફએસ_બ્લોક_ચકાસણી")) return 1;
    if (token_matches(parser, name, "ipfs_pin_add")) return 1;
    if (token_matches(parser, name, "ipfs_pin_umero")) return 1;
    if (token_matches(parser, name, "આઈપીએફએસ_પિન_ઉમેરો")) return 1;
    if (token_matches(parser, name, "ipfs_pin_list")) return 1;
    if (token_matches(parser, name, "ipfs_pin_yadi")) return 1;
    if (token_matches(parser, name, "આઈપીએફએસ_પિન_યાદી")) return 1;

    /* Pillar 4: Pehchan (ઓળખ) W3C Decentralized Identifiers & Verifiable Credentials */
    if (token_matches(parser, name, "did_create")) return 1;
    if (token_matches(parser, name, "did_bnavo")) return 1;
    if (token_matches(parser, name, "ડીઆઈડી_બનાવો")) return 1;
    if (token_matches(parser, name, "did_document_resolve")) return 1;
    if (token_matches(parser, name, "did_dastavej_shodho")) return 1;
    if (token_matches(parser, name, "ડીઆઈડી_દસ્તાવેજ_શોધો")) return 1;
    if (token_matches(parser, name, "vc_issue")) return 1;
    if (token_matches(parser, name, "vc_aapo")) return 1;
    if (token_matches(parser, name, "વીસી_આપો")) return 1;
    if (token_matches(parser, name, "vc_sign")) return 1;
    if (token_matches(parser, name, "vc_sahikaro")) return 1;
    if (token_matches(parser, name, "વીસી_સહીકરો")) return 1;
    if (token_matches(parser, name, "vc_verify")) return 1;
    if (token_matches(parser, name, "vc_chakasani")) return 1;
    if (token_matches(parser, name, "વીસી_ચકાસણી")) return 1;
    if (token_matches(parser, name, "vp_create")) return 1;
    if (token_matches(parser, name, "vp_bnavo")) return 1;
    if (token_matches(parser, name, "વીપી_બનાવો")) return 1;

    return 0;
}


/* === GujaratiLang v5.5.0: Veg-VM Parallel Actor Pool, Vidya-DAP & Packaging === */
static int is_builtin_v55(Parser *parser, Token name)
{
    if (token_matches(parser, name, "vm_actor_spawn") || token_matches(parser, name, "veg_actor_janma") || token_matches(parser, name, "વેગ_એક્ટર_જન્મ")) return 1;
    if (token_matches(parser, name, "vm_actor_send") || token_matches(parser, name, "veg_actor_moklo") || token_matches(parser, name, "વેગ_એક્ટર_મોકલો")) return 1;
    if (token_matches(parser, name, "vm_actor_run_pool") || token_matches(parser, name, "veg_actor_pool_chalavo") || token_matches(parser, name, "વેગ_એક્ટર_પૂલ_ચલાવો")) return 1;
    if (token_matches(parser, name, "vm_actor_state") || token_matches(parser, name, "veg_actor_sthiti") || token_matches(parser, name, "વેગ_એક્ટર_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "dap_session_start") || token_matches(parser, name, "vidya_dap_sharu") || token_matches(parser, name, "વિદ્યા_ડેપ_શરૂ")) return 1;
    if (token_matches(parser, name, "dap_step") || token_matches(parser, name, "vidya_dap_paglu") || token_matches(parser, name, "વિદ્યા_ડેપ_પગલું")) return 1;
    if (token_matches(parser, name, "dap_evaluate") || token_matches(parser, name, "vidya_dap_mulya") || token_matches(parser, name, "વિદ્યા_ડેપ_મૂલ્ય")) return 1;
    if (token_matches(parser, name, "android_package_project") || token_matches(parser, name, "android_project_bandho") || token_matches(parser, name, "એન્ડ્રોઇડ_પ્રોજેક્ટ_બાંધો")) return 1;
    if (token_matches(parser, name, "wasm_package_app") || token_matches(parser, name, "veg_wasm_app_package") || token_matches(parser, name, "વેગ_વોસમ_એપ_પેકેજ")) return 1;
    if (token_matches(parser, name, "win_mouse_move") || token_matches(parser, name, "tantra_mouse_halavo") || token_matches(parser, name, "તંત્ર_માઉસ_હલાવો")) return 1;
    if (token_matches(parser, name, "win_mouse_pos") || token_matches(parser, name, "tantra_mouse_sthan") || token_matches(parser, name, "તંત્ર_માઉસ_સ્થાન")) return 1;
    if (token_matches(parser, name, "win_mouse_click") || token_matches(parser, name, "tantra_mouse_dabavo") || token_matches(parser, name, "તંત્ર_માઉસ_દબાવો")) return 1;
    if (token_matches(parser, name, "win_mouse_scroll") || token_matches(parser, name, "tantra_mouse_scroll") || token_matches(parser, name, "તંત્ર_માઉસ_સ્ક્રોલ")) return 1;
    if (token_matches(parser, name, "win_key_press") || token_matches(parser, name, "tantra_kunj_dabavo") || token_matches(parser, name, "તંત્ર_કુંજ_દબાવો")) return 1;
    if (token_matches(parser, name, "win_key_combo") || token_matches(parser, name, "tantra_kunj_jodi") || token_matches(parser, name, "તંત્ર_કુંજ_જોડી")) return 1;
    if (token_matches(parser, name, "win_type_text") || token_matches(parser, name, "tantra_lakhan_type") || token_matches(parser, name, "તંત્ર_લખાણ_ટાઇપ")) return 1;
    if (token_matches(parser, name, "win_key_state") || token_matches(parser, name, "tantra_kunj_sthiti") || token_matches(parser, name, "તંત્ર_કુંજ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "win_clipboard_get") || token_matches(parser, name, "tantra_clip_lavo") || token_matches(parser, name, "તંત્ર_ક્લિપ_લાવો")) return 1;
    if (token_matches(parser, name, "win_clipboard_set") || token_matches(parser, name, "tantra_clip_muko") || token_matches(parser, name, "તંત્ર_ક્લિપ_મૂકો")) return 1;
    if (token_matches(parser, name, "win_window_list") || token_matches(parser, name, "tantra_bari_yadi") || token_matches(parser, name, "તંત્ર_બારી_યાદી")) return 1;
    if (token_matches(parser, name, "win_window_focus") || token_matches(parser, name, "tantra_bari_dhyan") || token_matches(parser, name, "તંત્ર_બારી_ધ્યાન")) return 1;
    if (token_matches(parser, name, "win_window_state") || token_matches(parser, name, "tantra_bari_sthiti") || token_matches(parser, name, "તંત્ર_બારી_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "win_idle_ms") || token_matches(parser, name, "tantra_niskriya_ms") || token_matches(parser, name, "તંત્ર_નિષ્ક્રિય_મીસે")) return 1;
    if (token_matches(parser, name, "ffi_buf_alloc") || token_matches(parser, name, "ffi_buffer_banavo") || token_matches(parser, name, "એફએફઆઈ_બફર_બનાવો")) return 1;
    if (token_matches(parser, name, "ffi_buf_write") || token_matches(parser, name, "ffi_buffer_lakho") || token_matches(parser, name, "એફએફઆઈ_બફર_લખો")) return 1;
    if (token_matches(parser, name, "ffi_buf_read") || token_matches(parser, name, "ffi_buffer_vancho") || token_matches(parser, name, "એફએફઆઈ_બફર_વાંચો")) return 1;
    if (token_matches(parser, name, "ffi_buf_free") || token_matches(parser, name, "ffi_buffer_mukt") || token_matches(parser, name, "એફએફઆઈ_બફર_મુક્ત")) return 1;
    if (token_matches(parser, name, "ffi_win32_call") || token_matches(parser, name, "win_dll_call") || token_matches(parser, name, "વિન_ડીએલએલ_કોલ")) return 1;
    if (token_matches(parser, name, "ffi_last_error")) return 1;
    if (token_matches(parser, name, "win_reg_read") || token_matches(parser, name, "win_reg_vancho") || token_matches(parser, name, "વિન_રજી_વાંચો")) return 1;
    if (token_matches(parser, name, "win_reg_write") || token_matches(parser, name, "win_reg_lakho") || token_matches(parser, name, "વિન_રજી_લખો")) return 1;
    if (token_matches(parser, name, "win_reg_list") || token_matches(parser, name, "win_reg_yadi") || token_matches(parser, name, "વિન_રજી_યાદી")) return 1;
    if (token_matches(parser, name, "win_process_list") || token_matches(parser, name, "win_prakriya_yadi") || token_matches(parser, name, "વિન_પ્રક્રિયા_યાદી")) return 1;
    if (token_matches(parser, name, "win_process_kill") || token_matches(parser, name, "win_prakriya_bandh") || token_matches(parser, name, "વિન_પ્રક્રિયા_બંધ")) return 1;
    if (token_matches(parser, name, "win_service_status") || token_matches(parser, name, "win_seva_sthiti") || token_matches(parser, name, "વિન_સેવા_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "win_shell_exec") || token_matches(parser, name, "win_aadesh_chalavo") || token_matches(parser, name, "વિન_આદેશ_ચલાવો")) return 1;
    if (token_matches(parser, name, "win_power_action") || token_matches(parser, name, "win_urja_kriya") || token_matches(parser, name, "વિન_ઊર્જા_ક્રિયા")) return 1;
    if (token_matches(parser, name, "win_tts_speak") || token_matches(parser, name, "win_avaj_bolo") || token_matches(parser, name, "વિન_અવાજ_બોલો")) return 1;
    if (token_matches(parser, name, "hw_serial_list") || token_matches(parser, name, "hw_serial_yadi") || token_matches(parser, name, "યંત્ર_સીરીયલ_યાદી")) return 1;
    if (token_matches(parser, name, "hw_serial_open") || token_matches(parser, name, "hw_serial_kholo") || token_matches(parser, name, "યંત્ર_સીરીયલ_ખોલો")) return 1;
    if (token_matches(parser, name, "hw_serial_write") || token_matches(parser, name, "hw_serial_lakho") || token_matches(parser, name, "યંત્ર_સીરીયલ_લખો")) return 1;
    if (token_matches(parser, name, "hw_serial_read") || token_matches(parser, name, "hw_serial_vancho") || token_matches(parser, name, "યંત્ર_સીરીયલ_વાંચો")) return 1;
    if (token_matches(parser, name, "hw_serial_close") || token_matches(parser, name, "hw_serial_bandh") || token_matches(parser, name, "યંત્ર_સીરીયલ_બંધ")) return 1;
    if (token_matches(parser, name, "hw_usb_list") || token_matches(parser, name, "hw_usb_yadi") || token_matches(parser, name, "યંત્ર_યુએસબી_યાદી")) return 1;
    if (token_matches(parser, name, "hw_hid_list") || token_matches(parser, name, "hw_hid_yadi") || token_matches(parser, name, "યંત્ર_એચઆઈડી_યાદી")) return 1;
    if (token_matches(parser, name, "hw_hid_open") || token_matches(parser, name, "hw_hid_kholo") || token_matches(parser, name, "યંત્ર_એચઆઈડી_ખોલો")) return 1;
    if (token_matches(parser, name, "hw_hid_write") || token_matches(parser, name, "hw_hid_lakho") || token_matches(parser, name, "યંત્ર_એચઆઈડી_લખો")) return 1;
    if (token_matches(parser, name, "hw_hid_read") || token_matches(parser, name, "hw_hid_vancho") || token_matches(parser, name, "યંત્ર_એચઆઈડી_વાંચો")) return 1;
    if (token_matches(parser, name, "hw_hid_close") || token_matches(parser, name, "hw_hid_bandh") || token_matches(parser, name, "યંત્ર_એચઆઈડી_બંધ")) return 1;
    if (token_matches(parser, name, "hw_gamepad_state") || token_matches(parser, name, "hw_gamepad_sthiti") || token_matches(parser, name, "યંત્ર_ગેમપેડ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "hw_gamepad_rumble") || token_matches(parser, name, "hw_gamepad_kampan") || token_matches(parser, name, "યંત્ર_ગેમપેડ_કંપન")) return 1;
    if (token_matches(parser, name, "hw_gpu_list") || token_matches(parser, name, "hw_gpu_yadi") || token_matches(parser, name, "યંત્ર_જીપીયુ_યાદી")) return 1;
    if (token_matches(parser, name, "hw_monitors") || token_matches(parser, name, "hw_display_yadi") || token_matches(parser, name, "યંત્ર_મોનિટર_યાદી")) return 1;
    if (token_matches(parser, name, "hw_audio_devices") || token_matches(parser, name, "hw_dhvani_yadi") || token_matches(parser, name, "યંત્ર_ધ્વનિ_યાદી")) return 1;
    if (token_matches(parser, name, "hw_disks_list") || token_matches(parser, name, "hw_disk_yadi") || token_matches(parser, name, "યંત્ર_ડિસ્ક_યાદી")) return 1;
    if (token_matches(parser, name, "hw_printers_list") || token_matches(parser, name, "hw_printer_yadi") || token_matches(parser, name, "યંત્ર_પ્રિન્ટર_યાદી")) return 1;
    if (token_matches(parser, name, "hw_print_raw") || token_matches(parser, name, "hw_chhapo_raw") || token_matches(parser, name, "યંત્ર_છાપો_રો")) return 1;
    if (token_matches(parser, name, "hw_bluetooth_scan") || token_matches(parser, name, "hw_bluetooth_shodh") || token_matches(parser, name, "યંત્ર_બ્લુટુથ_શોધ")) return 1;
    if (token_matches(parser, name, "hw_camera_list") || token_matches(parser, name, "hw_camera_yadi") || token_matches(parser, name, "યંત્ર_કેમેરા_યાદી")) return 1;
    if (token_matches(parser, name, "hw_scan_all") || token_matches(parser, name, "hw_samagra_tapas") || token_matches(parser, name, "યંત્ર_સમગ્ર_તપાસ")) return 1;
    return 0;
}

/* === GujaratiLang v5.6.0: Actor Supervision/Channels, Live DAP, GPU Compute & UIA/Camera === */
static int is_builtin_v56(Parser *parser, Token name)
{
    if (token_matches(parser, name, "vm_chan_create") || token_matches(parser, name, "veg_chan_banavo") || token_matches(parser, name, "વેગ_ચેનલ_બનાવો")) return 1;
    if (token_matches(parser, name, "vm_chan_send") || token_matches(parser, name, "veg_chan_moklo") || token_matches(parser, name, "વેગ_ચેનલ_મોકલો")) return 1;
    if (token_matches(parser, name, "vm_chan_recv") || token_matches(parser, name, "veg_chan_melavo") || token_matches(parser, name, "વેગ_ચેનલ_મેળવો")) return 1;
    if (token_matches(parser, name, "vm_chan_stats") || token_matches(parser, name, "veg_chan_sthiti") || token_matches(parser, name, "વેગ_ચેનલ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "vm_supervisor_create") || token_matches(parser, name, "veg_sup_banavo") || token_matches(parser, name, "વેગ_સુપર_બનાવો")) return 1;
    if (token_matches(parser, name, "vm_supervisor_add_child") || token_matches(parser, name, "veg_sup_umero") || token_matches(parser, name, "વેગ_સુપર_ઉમેરો")) return 1;
    if (token_matches(parser, name, "vm_supervisor_run") || token_matches(parser, name, "veg_sup_chalavo") || token_matches(parser, name, "વેગ_સુપર_ચલાવો")) return 1;
    if (token_matches(parser, name, "dap_handle_packet") || token_matches(parser, name, "vidya_dap_sandesh") || token_matches(parser, name, "વિદ્યા_ડેપ_સંદેશ")) return 1;
    if (token_matches(parser, name, "dap_server_listen_once") || token_matches(parser, name, "vidya_dap_seva")) return 1;
    if (token_matches(parser, name, "gpu_compute_info") || token_matches(parser, name, "gpu_yantra_mahiti") || token_matches(parser, name, "જીપીયુ_યંત્ર_માહિતી")) return 1;
    if (token_matches(parser, name, "gpu_buffer_create") || token_matches(parser, name, "gpu_buffer_banavo") || token_matches(parser, name, "જીપીયુ_બફર_બનાવો")) return 1;
    if (token_matches(parser, name, "gpu_buffer_write") || token_matches(parser, name, "gpu_buffer_lakho") || token_matches(parser, name, "જીપીયુ_બફર_લખો")) return 1;
    if (token_matches(parser, name, "gpu_buffer_read") || token_matches(parser, name, "gpu_buffer_vancho") || token_matches(parser, name, "જીપીયુ_બફર_વાંચો")) return 1;
    if (token_matches(parser, name, "gpu_vector_add") || token_matches(parser, name, "gpu_vector_sarvalo") || token_matches(parser, name, "જીપીયુ_વેક્ટર_સરવાળો")) return 1;
    if (token_matches(parser, name, "gpu_matmul") || token_matches(parser, name, "gpu_matrix_gunakar") || token_matches(parser, name, "જીપીયુ_મેટ્રિક્સ_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "gpu_fft_batch") || token_matches(parser, name, "gpu_fft_ganatari") || token_matches(parser, name, "જીપીયુ_એફએફટી_ગણતરી")) return 1;
    if (token_matches(parser, name, "win_uia_find") || token_matches(parser, name, "tantra_uia_shodh") || token_matches(parser, name, "તંત્ર_યુઆઈએ_શોધ")) return 1;
    if (token_matches(parser, name, "win_uia_click") || token_matches(parser, name, "tantra_uia_click") || token_matches(parser, name, "તંત્ર_યુઆઈએ_ક્લિક")) return 1;
    if (token_matches(parser, name, "win_uia_get_text") || token_matches(parser, name, "tantra_uia_lakhan") || token_matches(parser, name, "તંત્ર_યુઆઈએ_લખાણ")) return 1;
    if (token_matches(parser, name, "hw_camera_snapshot") || token_matches(parser, name, "hw_camera_chhavi") || token_matches(parser, name, "યંત્ર_કેમેરા_છબી")) return 1;
    if (token_matches(parser, name, "win_hotkey_poll") || token_matches(parser, name, "tantra_hotkey_tapas") || token_matches(parser, name, "તંત્ર_હોટકી_તપાસ")) return 1;
    return 0;
}

/* === GujaratiLang v5.7.0: Distributed Actors, SPIR-V Compute, Cross-OS RPA & VM Profiler === */
static int is_builtin_v57(Parser *parser, Token name)
{
    if (token_matches(parser, name, "vm_cluster_start") || token_matches(parser, name, "veg_cluster_sharu") || token_matches(parser, name, "વેગ_ક્લસ્ટર_શરૂ")) return 1;
    if (token_matches(parser, name, "vm_cluster_join") || token_matches(parser, name, "veg_cluster_jodo") || token_matches(parser, name, "વેગ_ક્લસ્ટર_જોડો")) return 1;
    if (token_matches(parser, name, "vm_cluster_nodes") || token_matches(parser, name, "veg_cluster_yadi") || token_matches(parser, name, "વેગ_ક્લસ્ટર_યાદી")) return 1;
    if (token_matches(parser, name, "vm_actor_remote_spawn") || token_matches(parser, name, "veg_actor_door_janma") || token_matches(parser, name, "વેગ_એક્ટર_દૂર_જન્મ")) return 1;
    if (token_matches(parser, name, "vm_actor_remote_send") || token_matches(parser, name, "veg_actor_door_moklo") || token_matches(parser, name, "વેગ_એક્ટર_દૂર_મોકલો")) return 1;
    if (token_matches(parser, name, "vm_cluster_stop") || token_matches(parser, name, "veg_cluster_bandh") || token_matches(parser, name, "વેગ_ક્લસ્ટર_બંધ")) return 1;
    if (token_matches(parser, name, "vm_profile_start") || token_matches(parser, name, "veg_profile_sharu") || token_matches(parser, name, "વેગ_પ્રોફાઇલ_શરૂ")) return 1;
    if (token_matches(parser, name, "vm_profile_report") || token_matches(parser, name, "veg_profile_aheval") || token_matches(parser, name, "વેગ_પ્રોફાઇલ_અહેવાલ")) return 1;
    if (token_matches(parser, name, "gpu_shader_compile_spirv") || token_matches(parser, name, "gpu_shader_spirv") || token_matches(parser, name, "જીપીયુ_શેડર_સ્પિરવી")) return 1;
    if (token_matches(parser, name, "gpu_shader_validate") || token_matches(parser, name, "gpu_shader_tapas") || token_matches(parser, name, "જીપીયુ_શેડર_તપાસ")) return 1;
    if (token_matches(parser, name, "gpu_pipeline_create") || token_matches(parser, name, "gpu_pipeline_banavo") || token_matches(parser, name, "જીપીયુ_પાઇપલાઇન_બનાવો")) return 1;
    if (token_matches(parser, name, "gpu_dispatch_kernel") || token_matches(parser, name, "gpu_kernel_chalavo") || token_matches(parser, name, "જીપીયુ_કર્નેલ_ચલાવો")) return 1;
    if (token_matches(parser, name, "hw_rpa_capabilities") || token_matches(parser, name, "tantra_rpa_kshamta") || token_matches(parser, name, "તંત્ર_આરપીએ_ક્ષમતા")) return 1;
    if (token_matches(parser, name, "hw_camera_stream_step") || token_matches(parser, name, "hw_camera_pravah") || token_matches(parser, name, "યંત્ર_કેમેરા_પ્રવાહ")) return 1;
    return 0;
}

/* === GujaratiLang v5.8.0: Hybrid RAG, Multi-Turn AI Agents, GPU Attention & Native HPixel === */
static int is_builtin_v58(Parser *parser, Token name)
{
    if (token_matches(parser, name, "rag_chunk_document") || token_matches(parser, name, "rag_khand_banavo") || token_matches(parser, name, "રેગ_ખંડ_બનાવો")) return 1;
    if (token_matches(parser, name, "rag_hybrid_index") || token_matches(parser, name, "rag_sankar_suchi") || token_matches(parser, name, "રેગ_સંકર_સૂચિ")) return 1;
    if (token_matches(parser, name, "rag_hybrid_search") || token_matches(parser, name, "rag_sankar_shodh") || token_matches(parser, name, "રેગ_સંકર_શોધ")) return 1;
    if (token_matches(parser, name, "ai_structured_json") || token_matches(parser, name, "ai_dhancha_json") || token_matches(parser, name, "એઆઈ_ઢાંચા_જેસન")) return 1;
    if (token_matches(parser, name, "ai_agent_create") || token_matches(parser, name, "ai_doot_banavo") || token_matches(parser, name, "એઆઈ_દૂત_બનાવો")) return 1;
    if (token_matches(parser, name, "ai_agent_step") || token_matches(parser, name, "ai_doot_paglu") || token_matches(parser, name, "એઆઈ_દૂત_પગલું")) return 1;
    if (token_matches(parser, name, "ai_chat_serve") || token_matches(parser, name, "ai_samvad_seva") || token_matches(parser, name, "એઆઈ_સંવાદ_સેવા")) return 1;
    if (token_matches(parser, name, "ai_tensor_matmul") || token_matches(parser, name, "ai_matrix_gunakar") || token_matches(parser, name, "એઆઈ_મેટ્રિક્સ_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "ai_softmax") || token_matches(parser, name, "ai_softmax_ganatari") || token_matches(parser, name, "એઆઈ_સોફ્ટમેક્સ")) return 1;
    if (token_matches(parser, name, "ai_layer_norm") || token_matches(parser, name, "ai_sthar_naman") || token_matches(parser, name, "એઆઈ_સ્તર_નમન")) return 1;
    if (token_matches(parser, name, "ai_attention_step") || token_matches(parser, name, "ai_dhyan_paglu") || token_matches(parser, name, "એઆઈ_ધ્યાન_પગલું")) return 1;
    if (token_matches(parser, name, "hpixel_parse_meta") || token_matches(parser, name, "hpixel_mahiti") || token_matches(parser, name, "એચપિક્સેલ_માહિતી")) return 1;
    if (token_matches(parser, name, "hpixel_emit_rpc_client") || token_matches(parser, name, "hpixel_rpc_banavo") || token_matches(parser, name, "એચપિક્સેલ_આરપીસી_બનાવો")) return 1;
    if (token_matches(parser, name, "hpixel_serve") || token_matches(parser, name, "hpixel_seva") || token_matches(parser, name, "એચપિક્સેલ_સેવા")) return 1;
    return 0;
}

/* === GujaratiLang v6.0.0: Zero-Copy GGUF, Guardrails, HPixel Studio, Vulkan DAG, Raft TCP, Veg-VM v6, Wayland/HID === */
static int is_builtin_v60(Parser *parser, Token name)
{
    if (token_matches(parser, name, "gguf_mmap_open") || token_matches(parser, name, "satya_mmap_open") || token_matches(parser, name, "સત્ય_મેપ_ખોલો")) return 1;
    if (token_matches(parser, name, "gguf_q4_dot") || token_matches(parser, name, "gguf_q4_gunakar") || token_matches(parser, name, "જીજીયુએફ_q4_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "gguf_q8_dot") || token_matches(parser, name, "gguf_q8_gunakar") || token_matches(parser, name, "જીજીયુએફ_q8_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "ai_kv_cache_compact") || token_matches(parser, name, "ai_kv_sankuchit") || token_matches(parser, name, "એઆઈ_કેવી_સંકુચિત")) return 1;
    if (token_matches(parser, name, "ai_beam_sample") || token_matches(parser, name, "ai_beam_pasand") || token_matches(parser, name, "એઆઈ_બીમ_પસંદ")) return 1;
    if (token_matches(parser, name, "ai_speculative_step") || token_matches(parser, name, "ai_anuman_paglu") || token_matches(parser, name, "એઆઈ_અનુમાન_પગલું")) return 1;
    if (token_matches(parser, name, "ai_memory_graph_add") || token_matches(parser, name, "ai_smriti_jodo") || token_matches(parser, name, "એઆઈ_સ્મૃતિ_જોડો")) return 1;
    if (token_matches(parser, name, "ai_memory_graph_query") || token_matches(parser, name, "ai_smriti_shodh") || token_matches(parser, name, "એઆઈ_સ્મૃતિ_શોધ")) return 1;
    if (token_matches(parser, name, "ai_guardrail_scan") || token_matches(parser, name, "ai_suraksha_tapas") || token_matches(parser, name, "એઆઈ_સુરક્ષા_તપાસ")) return 1;
    if (token_matches(parser, name, "rag_hybrid_rerank") || token_matches(parser, name, "rag_punah_kram") || token_matches(parser, name, "રેગ_પુનઃક્રમ")) return 1;
    if (token_matches(parser, name, "ai_chat_serve_v2") || token_matches(parser, name, "ai_samvad_seva_v2") || token_matches(parser, name, "એઆઈ_સંવાદ_સેવા_v2")) return 1;
    if (token_matches(parser, name, "hpixel_studio_init") || token_matches(parser, name, "hpixel_studio_banavo") || token_matches(parser, name, "એચપિક્સેલ_સ્ટુડિયો_બનાવો")) return 1;
    if (token_matches(parser, name, "hpixel_watch_check") || token_matches(parser, name, "hpixel_jovo") || token_matches(parser, name, "એચપિક્સેલ_જોવો")) return 1;
    if (token_matches(parser, name, "hpixel_ws_broadcast") || token_matches(parser, name, "hpixel_ws_prasaran") || token_matches(parser, name, "એચપિક્સેલ_ડબલ્યુએસ_પ્રસારણ")) return 1;
    if (token_matches(parser, name, "gpu_vk_pipeline_build") || token_matches(parser, name, "gpu_vk_pipeline_banavo") || token_matches(parser, name, "જીપીયુ_વલ્કન_પાઇપલાઇન")) return 1;
    if (token_matches(parser, name, "gpu_command_graph_create") || token_matches(parser, name, "gpu_aadesh_naksho_banavo") || token_matches(parser, name, "જીપીયુ_આદેશ_નકશો_બનાવો")) return 1;
    if (token_matches(parser, name, "gpu_command_graph_add") || token_matches(parser, name, "gpu_aadesh_naksho_jodo") || token_matches(parser, name, "જીપીયુ_આદેશ_નકશો_જોડો")) return 1;
    if (token_matches(parser, name, "gpu_command_graph_exec") || token_matches(parser, name, "gpu_aadesh_naksho_chalavo") || token_matches(parser, name, "જીપીયુ_આદેશ_નકશો_ચલાવો")) return 1;
    if (token_matches(parser, name, "vm_cluster_raft_append_tcp") || token_matches(parser, name, "veg_cluster_raft_tcp") || token_matches(parser, name, "વેગ_ક્લસ્ટર_રાફ્ટ_ટીસીપી")) return 1;
    if (token_matches(parser, name, "vm_cluster_snapshot_save") || token_matches(parser, name, "veg_cluster_snapshot_sakho") || token_matches(parser, name, "વેગ_ક્લસ્ટર_સ્નેપશોટ_સાચવો")) return 1;
    if (token_matches(parser, name, "vm_cluster_snapshot_load") || token_matches(parser, name, "veg_cluster_snapshot_vancho") || token_matches(parser, name, "વેગ_ક્લસ્ટર_સ્નેપશોટ_વાંચો")) return 1;
    if (token_matches(parser, name, "vm_cluster_heartbeat") || token_matches(parser, name, "veg_cluster_heartbeat") || token_matches(parser, name, "વેગ_ક્લસ્ટર_ધબકારા")) return 1;
    if (token_matches(parser, name, "vm_trace_record") || token_matches(parser, name, "veg_trace_nondho") || token_matches(parser, name, "વેગ_ટ્રેસ_નોંધો")) return 1;
    if (token_matches(parser, name, "vm_memory_stats") || token_matches(parser, name, "veg_smriti_mahiti") || token_matches(parser, name, "વેગ_સ્મૃતિ_માહિતી")) return 1;
    if (token_matches(parser, name, "win_wayland_portal_probe") || token_matches(parser, name, "tantra_wayland_portal") || token_matches(parser, name, "તંત્ર_વેલેન્ડ_પોર્ટલ")) return 1;
    if (token_matches(parser, name, "hw_camera_frame_decode") || token_matches(parser, name, "hw_camera_frame_ukelo") || token_matches(parser, name, "યંત્ર_કેમેરા_ફ્રેમ_ઉકેલો")) return 1;
    if (token_matches(parser, name, "win_quartz_event_test") || token_matches(parser, name, "tantra_quartz_parikshan") || token_matches(parser, name, "તંત્ર_ક્વાર્ટઝ_પરીક્ષણ")) return 1;
    if (token_matches(parser, name, "hw_usb_hid_report_parse") || token_matches(parser, name, "hw_usb_hid_visheshan") || token_matches(parser, name, "યંત્ર_યુએસબી_હિડ_વિશ્લેષણ")) return 1;
    return 0;
}

/* === GujaratiLang v5.9.0: Raft Clustering, Vulkan Caps/Reductions & Wayland/Camera === */
static int is_builtin_v59(Parser *parser, Token name)
{
    if (token_matches(parser, name, "vm_cluster_elect") || token_matches(parser, name, "veg_cluster_chuntani") || token_matches(parser, name, "વેગ_ક્લસ્ટર_ચૂંટણી")) return 1;
    if (token_matches(parser, name, "vm_cluster_replicate") || token_matches(parser, name, "veg_cluster_nakal") || token_matches(parser, name, "વેગ_ક્લસ્ટર_નકલ")) return 1;
    if (token_matches(parser, name, "vm_cluster_log_state") || token_matches(parser, name, "veg_cluster_log") || token_matches(parser, name, "વેગ_ક્લસ્ટર_લોગ")) return 1;
    if (token_matches(parser, name, "gpu_vulkan_caps") || token_matches(parser, name, "gpu_vulkan_kshamta") || token_matches(parser, name, "જીપીયુ_વલ્કન_ક્ષમતા")) return 1;
    if (token_matches(parser, name, "gpu_reduce_sum") || token_matches(parser, name, "gpu_sarvalo") || token_matches(parser, name, "જીપીયુ_સરવાળો")) return 1;
    if (token_matches(parser, name, "gpu_dot") || token_matches(parser, name, "gpu_bindu_gunakar") || token_matches(parser, name, "જીપીયુ_બિંદુ_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "win_wayland_caps") || token_matches(parser, name, "tantra_wayland_kshamta") || token_matches(parser, name, "તંત્ર_વેલેન્ડ_ક્ષમતા")) return 1;
    if (token_matches(parser, name, "hw_camera_probe") || token_matches(parser, name, "hw_camera_tapas") || token_matches(parser, name, "યંત્ર_કેમેરા_તપાસ")) return 1;
    return 0;
}

/* === GujaratiLang v5.4.0: Satya-GGUF v4, S.A.R.T.H.I. v2 & HPApiClient v2 === */
static int is_builtin_v54(Parser *parser, Token name)
{
    if (token_matches(parser, name, "gguf_write_model") || token_matches(parser, name, "satya_gguf4_namuno") || token_matches(parser, name, "સત્ય_જીજીયુએફ૪_નમૂનો")) return 1;
    if (token_matches(parser, name, "gguf_load_model") || token_matches(parser, name, "satya_gguf4_lavo") || token_matches(parser, name, "સત્ય_જીજીયુએફ૪_લાવો")) return 1;
    if (token_matches(parser, name, "gguf_kv_infer") || token_matches(parser, name, "satya_gguf4_anumana") || token_matches(parser, name, "સત્ય_જીજીયુએફ૪_અનુમાન")) return 1;
    if (token_matches(parser, name, "llm_serve_sse_step") || token_matches(parser, name, "llm_sse_seva") || token_matches(parser, name, "એલએલએમ_એસએસઈ_સેવા")) return 1;
    if (token_matches(parser, name, "sarthi_mic_capture") || token_matches(parser, name, "sarthi_dhvani_pakdo") || token_matches(parser, name, "સારથી_ધ્વનિ_પકડો")) return 1;
    if (token_matches(parser, name, "sarthi_vision_analyze") || token_matches(parser, name, "sarthi_drashya_vishleshan") || token_matches(parser, name, "સારથી_દ્રશ્ય_વિશ્લેષણ")) return 1;
    if (token_matches(parser, name, "sarthi_agent_loop") || token_matches(parser, name, "sarthi_swayam_chakra") || token_matches(parser, name, "સારથી_સ્વયં_ચક્ર")) return 1;
    if (token_matches(parser, name, "api_generate_tests") || token_matches(parser, name, "api_parikshan_banavo") || token_matches(parser, name, "એપીઆઈ_પરીક્ષણ_બનાવો")) return 1;
    if (token_matches(parser, name, "api_live_suite") || token_matches(parser, name, "api_jivanta_parikshan") || token_matches(parser, name, "એપીઆઈ_જીવંત_પરીક્ષણ")) return 1;
    if (token_matches(parser, name, "api_sync_encrypt") || token_matches(parser, name, "api_surakshit_samay") || token_matches(parser, name, "એપીઆઈ_સુરક્ષિત_સમન્વય")) return 1;
    return 0;
}

/* === GujaratiLang v5.3.0: Veg-VM v5, Vidya-IDE v2 & AOT Native Stdlib === */
static int is_builtin_v53(Parser *parser, Token name)
{
    if (token_matches(parser, name, "vm_run") || token_matches(parser, name, "veg_vm_v5_chalao") || token_matches(parser, name, "વેગ_વીએમ_પાંચ_ચલાવો")) return 1;
    if (token_matches(parser, name, "vm_status") || token_matches(parser, name, "veg_vm_sthiti") || token_matches(parser, name, "વેગ_વીએમ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "lsp_signature_help") || token_matches(parser, name, "vidya_sahay_sanket") || token_matches(parser, name, "વિદ્યા_સહાય_સંકેત")) return 1;
    if (token_matches(parser, name, "lsp_goto_definition") || token_matches(parser, name, "vidya_vyakhya_sthan") || token_matches(parser, name, "વિદ્યા_વ્યાખ્યા_સ્થાન")) return 1;
    if (token_matches(parser, name, "aot_transpile_c") || token_matches(parser, name, "aot_c_rupantar") || token_matches(parser, name, "એઓટી_સી_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "aot_compile_native") || token_matches(parser, name, "aot_sankalan") || token_matches(parser, name, "એઓટી_સંકલન")) return 1;
    return 0;
}

/* === GujaratiLang v5.2.0: Tarang-WS v2, Underbash Co-op, Veg-WASM, Veg-VM v4 & Khel-AI === */
static int is_builtin_v52(Parser *parser, Token name)
{
    if (token_matches(parser, name, "ws_accept_key") || token_matches(parser, name, "tarang_ws2_svikar_ki") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_સ્વીકાર_કી")) return 1;
    if (token_matches(parser, name, "ws_frame_encode") || token_matches(parser, name, "tarang_ws2_frame_bandho") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_ફ્રેમ_બાંધો")) return 1;
    if (token_matches(parser, name, "ws_frame_decode") || token_matches(parser, name, "tarang_ws2_frame_kholo") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_ફ્રેમ_ખોલો")) return 1;
    if (token_matches(parser, name, "ws_serve") || token_matches(parser, name, "tarang_ws2_seva") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_સેવા")) return 1;
    if (token_matches(parser, name, "ws_accept") || token_matches(parser, name, "tarang_ws2_svikaro") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_સ્વીકારો")) return 1;
    if (token_matches(parser, name, "ws_connect") || token_matches(parser, name, "tarang_ws2_jodo") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_જોડો")) return 1;
    if (token_matches(parser, name, "ws_send") || token_matches(parser, name, "tarang_ws2_moklo") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_મોકલો")) return 1;
    if (token_matches(parser, name, "ws_recv") || token_matches(parser, name, "tarang_ws2_lo") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_લો")) return 1;
    if (token_matches(parser, name, "ws_close") || token_matches(parser, name, "tarang_ws2_bandh") || token_matches(parser, name, "તરંગ_ડબલ્યુએસ૨_બંધ")) return 1;
    if (token_matches(parser, name, "ub_serve_multi") || token_matches(parser, name, "underbash_multi_seva") || token_matches(parser, name, "અંડરબેશ_મલ્ટિ_સેવા")) return 1;
    if (token_matches(parser, name, "ub_server_stop") || token_matches(parser, name, "underbash_seva_bandh") || token_matches(parser, name, "અંડરબેશ_સેવા_બંધ")) return 1;
    if (token_matches(parser, name, "ub_backend_dispatch") || token_matches(parser, name, "underbash_backend_vinanti") || token_matches(parser, name, "અંડરબેશ_બેકએન્ડ_વિનંતી")) return 1;
    if (token_matches(parser, name, "ub_studio_export") || token_matches(parser, name, "underbash_studio_nikas") || token_matches(parser, name, "અંડરબેશ_સ્ટુડિયો_નિકાસ")) return 1;
    if (token_matches(parser, name, "wasm_compile_game") || token_matches(parser, name, "veg_wasm_khel_banavo") || token_matches(parser, name, "વેગ_વોસમ_ખેલ_બનાવો")) return 1;
    if (token_matches(parser, name, "wasm_game_bundle") || token_matches(parser, name, "veg_wasm_khel_bundle") || token_matches(parser, name, "વેગ_વોસમ_ખેલ_બંડલ")) return 1;
    if (token_matches(parser, name, "khel3d_add_quad") || token_matches(parser, name, "khel3d_quad_umero") || token_matches(parser, name, "ખેલ૩ડી_ચતુષ્કોણ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "khel3d_set_texture") || token_matches(parser, name, "khel3d_chitra_set") || token_matches(parser, name, "ખેલ૩ડી_ચિત્ર_સેટ")) return 1;
    if (token_matches(parser, name, "game_platform_info") || token_matches(parser, name, "khel_platform_mahiti") || token_matches(parser, name, "ખેલ_પ્લેટફોર્મ_માહિતી")) return 1;
    if (token_matches(parser, name, "pathfind_astar") || token_matches(parser, name, "khel_ai_path_shodh") || token_matches(parser, name, "ખેલ_એઆઈ_પથ_શોધ")) return 1;
    return 0;
}

/* === GujaratiLang v5.1.0: Khel-Jivant Game Engine & Underbash-Setu === */
static int is_builtin_v51(Parser *parser, Token name)
{
    /* Phase 1: Khel-Window, Input & Timing */
    if (token_matches(parser, name, "game_window_open") || token_matches(parser, name, "khel_bari_kholo") || token_matches(parser, name, "ખેલ_બારી_ખોલો")) return 1;
    if (token_matches(parser, name, "game_window_present") || token_matches(parser, name, "khel_pardo_batavo") || token_matches(parser, name, "ખેલ_પડદો_બતાવો")) return 1;
    if (token_matches(parser, name, "game_poll_events") || token_matches(parser, name, "khel_ghatna_lo") || token_matches(parser, name, "ખેલ_ઘટના_લો")) return 1;
    if (token_matches(parser, name, "game_window_close") || token_matches(parser, name, "khel_bari_bandh") || token_matches(parser, name, "ખેલ_બારી_બંધ")) return 1;
    if (token_matches(parser, name, "input_key_down") || token_matches(parser, name, "khel_key_dabayeli") || token_matches(parser, name, "ખેલ_કી_દબાયેલી")) return 1;
    if (token_matches(parser, name, "input_key_pressed") || token_matches(parser, name, "khel_key_dabi") || token_matches(parser, name, "ખેલ_કી_દબી")) return 1;
    if (token_matches(parser, name, "input_inject_key") || token_matches(parser, name, "khel_key_moklo") || token_matches(parser, name, "ખેલ_કી_મોકલો")) return 1;
    if (token_matches(parser, name, "input_mouse_state") || token_matches(parser, name, "khel_mouse_sthiti") || token_matches(parser, name, "ખેલ_માઉસ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "time_delta") || token_matches(parser, name, "samay_antral") || token_matches(parser, name, "સમય_અંતરાલ")) return 1;
    if (token_matches(parser, name, "time_sleep_ms") || token_matches(parser, name, "samay_thambho") || token_matches(parser, name, "સમય_થાંભો")) return 1;
    /* Phase 2: Khel-2D Sprites, Tilemaps, Camera, Text & Particles */
    if (token_matches(parser, name, "canvas_clear") || token_matches(parser, name, "kenvas_saf_karo") || token_matches(parser, name, "કેનવાસ_સાફ_કરો")) return 1;
    if (token_matches(parser, name, "sprite_create") || token_matches(parser, name, "chitra_patra_banavo") || token_matches(parser, name, "ચિત્ર_પાત્ર_બનાવો")) return 1;
    if (token_matches(parser, name, "sprite_load_bmp") || token_matches(parser, name, "chitra_bmp_lavo") || token_matches(parser, name, "ચિત્ર_બીએમપી_લાવો")) return 1;
    if (token_matches(parser, name, "canvas_blit") || token_matches(parser, name, "kenvas_chhap_chitra") || token_matches(parser, name, "કેનવાસ_છાપ_ચિત્ર")) return 1;
    if (token_matches(parser, name, "tilemap_create") || token_matches(parser, name, "naksho_banavo") || token_matches(parser, name, "નકશો_બનાવો")) return 1;
    if (token_matches(parser, name, "tilemap_draw") || token_matches(parser, name, "naksho_doro") || token_matches(parser, name, "નકશો_દોરો")) return 1;
    if (token_matches(parser, name, "camera_create") || token_matches(parser, name, "khel_camera_banavo") || token_matches(parser, name, "ખેલ_કેમેરા_બનાવો")) return 1;
    if (token_matches(parser, name, "camera_shake") || token_matches(parser, name, "khel_camera_halavo") || token_matches(parser, name, "ખેલ_કેમેરા_હલાવો")) return 1;
    if (token_matches(parser, name, "camera_follow") || token_matches(parser, name, "khel_camera_pachho") || token_matches(parser, name, "ખેલ_કેમેરા_પાછો")) return 1;
    if (token_matches(parser, name, "particle_emit") || token_matches(parser, name, "kan_utsarjan") || token_matches(parser, name, "કણ_ઉત્સર્જન")) return 1;
    if (token_matches(parser, name, "particle_step") || token_matches(parser, name, "kan_chalavo") || token_matches(parser, name, "કણ_ચલાવો")) return 1;
    /* Phase 3: Real Gati v2 Physics & Niyantran v2 ECS */
    if (token_matches(parser, name, "physics_world") || token_matches(parser, name, "gati2_vishva") || token_matches(parser, name, "ગતિ૨_વિશ્વ")) return 1;
    if (token_matches(parser, name, "physics_body") || token_matches(parser, name, "gati2_vastu") || token_matches(parser, name, "ગતિ૨_વસ્તુ")) return 1;
    if (token_matches(parser, name, "physics_body_get") || token_matches(parser, name, "gati2_vastu_lo") || token_matches(parser, name, "ગતિ૨_વસ્તુ_લો")) return 1;
    if (token_matches(parser, name, "physics_body_set") || token_matches(parser, name, "gati2_vastu_set") || token_matches(parser, name, "ગતિ૨_વસ્તુ_સેટ")) return 1;
    if (token_matches(parser, name, "physics_step") || token_matches(parser, name, "gati2_chalavo") || token_matches(parser, name, "ગતિ૨_ચલાવો")) return 1;
    if (token_matches(parser, name, "physics_collide") || token_matches(parser, name, "gati2_takrav") || token_matches(parser, name, "ગતિ૨_ટકરાવ")) return 1;
    if (token_matches(parser, name, "ecs_create") || token_matches(parser, name, "niyantran_vishva") || token_matches(parser, name, "નિયંત્રણ_વિશ્વ")) return 1;
    if (token_matches(parser, name, "ecs_spawn") || token_matches(parser, name, "niyantran_janma") || token_matches(parser, name, "નિયંત્રણ_જન્મ")) return 1;
    if (token_matches(parser, name, "ecs_get") || token_matches(parser, name, "niyantran_lo") || token_matches(parser, name, "નિયંત્રણ_લો")) return 1;
    if (token_matches(parser, name, "ecs_set") || token_matches(parser, name, "niyantran_set") || token_matches(parser, name, "નિયંત્રણ_સેટ")) return 1;
    if (token_matches(parser, name, "ecs_find") || token_matches(parser, name, "niyantran_shodh") || token_matches(parser, name, "નિયંત્રણ_શોધ")) return 1;
    if (token_matches(parser, name, "ecs_destroy") || token_matches(parser, name, "niyantran_nash") || token_matches(parser, name, "નિયંત્રણ_નાશ")) return 1;
    /* Phase 4: Dhwani-SFX & Khel-Web HTML5 Game Bundler */
    if (token_matches(parser, name, "sfx_play") || token_matches(parser, name, "dhwani_sfx_vagado") || token_matches(parser, name, "ધ્વનિ_અસર_વગાડો")) return 1;
    if (token_matches(parser, name, "sfx_mix_wav") || token_matches(parser, name, "dhwani_sfx_mishran") || token_matches(parser, name, "ધ્વનિ_અસર_મિશ્રણ")) return 1;
    if (token_matches(parser, name, "game_bundle_html") || token_matches(parser, name, "khel_web_bundle") || token_matches(parser, name, "ખેલ_વેબ_બંડલ")) return 1;
    /* Phase 5: Khel-3D Software Rasterizer & Chalachitra Sprite-Sheet Bridge */
    if (token_matches(parser, name, "khel3d_add_mesh") || token_matches(parser, name, "khel3d_mesh_umero") || token_matches(parser, name, "ખેલ૩ડી_મેશ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "khel3d_render_canvas") || token_matches(parser, name, "khel3d_kenvas_doro") || token_matches(parser, name, "ખેલ૩ડી_કેનવાસ_દોરો")) return 1;
    if (token_matches(parser, name, "blender_export_spritesheet") || token_matches(parser, name, "chalachitra_sprite_patra") || token_matches(parser, name, "ચલચિત્ર_સ્પ્રાઇટ_પત્ર")) return 1;
    /* Phase 7: Underbash-Setu (Underbash 3D Engine, Modding & Live Runtime Bridge) */
    if (token_matches(parser, name, "ub_arena_create") || token_matches(parser, name, "underbash_akhaado_banavo") || token_matches(parser, name, "અંડરબેશ_અખાડો_બનાવો")) return 1;
    if (token_matches(parser, name, "ub_export_levels_js") || token_matches(parser, name, "underbash_levels_nikas") || token_matches(parser, name, "અંડરબેશ_લેવલ્સ_નિકાસ")) return 1;
    if (token_matches(parser, name, "ub_daily_seed") || token_matches(parser, name, "underbash_daini_beej") || token_matches(parser, name, "અંડરબેશ_દૈનિક_બીજ")) return 1;
    if (token_matches(parser, name, "ub_replay_verify") || token_matches(parser, name, "underbash_replay_tapas") || token_matches(parser, name, "અંડરબેશ_રીપ્લે_તપાસ")) return 1;
    if (token_matches(parser, name, "ub_serve_once") || token_matches(parser, name, "underbash_seva") || token_matches(parser, name, "અંડરબેશ_સેવા")) return 1;
    if (token_matches(parser, name, "ub_coop_sync") || token_matches(parser, name, "underbash_sahayog_sync") || token_matches(parser, name, "અંડરબેશ_સહયોગ_સિંક")) return 1;
    return 0;
}

/* === GujaratiLang v5.0.0: Vajra-HTTPS (Post-Quantum & Zero-Trust HTTP) === */
static int is_builtin_v50(Parser *parser, Token name)
{
    if (token_matches(parser, name, "pq_https_handshake") || token_matches(parser, name, "vajra_sandhi") || token_matches(parser, name, "વજ્ર_સંધિ")) return 1;
    if (token_matches(parser, name, "pq_https_seal") || token_matches(parser, name, "vajra_bandho") || token_matches(parser, name, "વજ્ર_બાંધો")) return 1;
    if (token_matches(parser, name, "pq_https_open") || token_matches(parser, name, "vajra_kholo") || token_matches(parser, name, "વજ્ર_ખોલો")) return 1;
    if (token_matches(parser, name, "pq_https_verify") || token_matches(parser, name, "vajra_chakasani") || token_matches(parser, name, "વજ્ર_ચકાસણી")) return 1;
    if (token_matches(parser, name, "pq_audit_url") || token_matches(parser, name, "vajra_tapas") || token_matches(parser, name, "વજ્ર_તપાસ")) return 1;
    if (token_matches(parser, name, "pq_https_serve_once") || token_matches(parser, name, "vajra_seva") || token_matches(parser, name, "વજ્ર_સેવા")) return 1;
    /* Phase 2: gjx & Kosh v2 (npm + npx ecosystem) */
    if (token_matches(parser, name, "gjx_exec") || token_matches(parser, name, "gjx_chalavo") || token_matches(parser, name, "જીજેએક્સ_ચલાવો")) return 1;
    if (token_matches(parser, name, "kosh_run_script") || token_matches(parser, name, "kosh_script_chalavo") || token_matches(parser, name, "કોષ_સ્ક્રિપ્ટ_ચલાવો")) return 1;
    if (token_matches(parser, name, "kosh_add_dependency") || token_matches(parser, name, "kosh_umero_pkg") || token_matches(parser, name, "કોષ_ઉમેરો_પેકેજ")) return 1;
    if (token_matches(parser, name, "kosh_cache_list") || token_matches(parser, name, "kosh_cache_yadi") || token_matches(parser, name, "કોષ_કેશ_યાદી")) return 1;
    /* Phase 3: gjfmt, gjtest & web:bundle */
    if (token_matches(parser, name, "gj_format_code") || token_matches(parser, name, "bhasha_format") || token_matches(parser, name, "ભાષા_ફોર્મેટ")) return 1;
    if (token_matches(parser, name, "gj_test_run") || token_matches(parser, name, "bhasha_pariksha") || token_matches(parser, name, "ભાષા_પરીક્ષા")) return 1;
    if (token_matches(parser, name, "web_bundle_html") || token_matches(parser, name, "web_bundle_bnavo") || token_matches(parser, name, "વેબ_બંડલ_બનાવો")) return 1;
    /* Phase 4: Veg-VM v3 Disassembler */
    if (token_matches(parser, name, "vm_disasm") || token_matches(parser, name, "veg_vm_disasm") || token_matches(parser, name, "વેગ_વીએમ_વર્ણન")) return 1;
    /* Phase 5: Chalachitra v2 (3D Text, Camera Orbit, Engine, Audio Sync) */
    if (token_matches(parser, name, "blender_add_text3d") || token_matches(parser, name, "chalachitra_akshar3d") || token_matches(parser, name, "ચલચિત્ર_અક્ષર3ડી")) return 1;
    if (token_matches(parser, name, "blender_camera_orbit") || token_matches(parser, name, "chalachitra_camera_parikrama") || token_matches(parser, name, "ચલચિત્ર_કેમેરા_પરિક્રમા")) return 1;
    if (token_matches(parser, name, "blender_set_engine") || token_matches(parser, name, "chalachitra_engine_set") || token_matches(parser, name, "ચલચિત્ર_એન્જિન_સેટ")) return 1;
    if (token_matches(parser, name, "blender_audio_sync") || token_matches(parser, name, "chalachitra_dhvani_gati") || token_matches(parser, name, "ચલચિત્ર_ધ્વનિ_ગતિ")) return 1;
    /* Phase 6: Satya-GGUF v3 Autoregressive Generation */
    if (token_matches(parser, name, "gguf_generate_tokens") || token_matches(parser, name, "gguf_shabd_sarjan") || token_matches(parser, name, "જીજીયુએફ_શબ્દ_સર્જન")) return 1;
    return 0;
}

/* === GujaratiLang v4.9.0: Jivant-Net, Veg-VM v2, Satya-Core & Chalachitra === */
static int is_builtin_v49(Parser *parser, Token name)
{
    /* Phase 1: Jivant-Net Live Relays & Collection CI Runner */
    if (token_matches(parser, name, "api_run_collection") || token_matches(parser, name, "api_sangrah_chalavo") || token_matches(parser, name, "એપીઆઈ_સંગ્રહ_ચલાવો")) return 1;
    if (token_matches(parser, name, "http_live_serve_once") || token_matches(parser, name, "http_jivant_seva") || token_matches(parser, name, "એચટીટીપી_જીવંત_સેવા")) return 1;
    /* Phase 2: Veg-VM v2 Binary Persistence */
    if (token_matches(parser, name, "vm_save_bc") || token_matches(parser, name, "vm_bytecode_sachvo") || token_matches(parser, name, "વીએમ_બાઇટકોડ_સાચવો")) return 1;
    if (token_matches(parser, name, "vm_load_bc") || token_matches(parser, name, "vm_bytecode_lavavo") || token_matches(parser, name, "વીએમ_બાઇટકોડ_લાવો")) return 1;
    /* Phase 3: Satya-GGUF v2 Metadata Inspector */
    if (token_matches(parser, name, "gguf_read_metadata") || token_matches(parser, name, "gguf_mahiti_vancho") || token_matches(parser, name, "જીજીયુએફ_માહિતી_વાંચો")) return 1;
    /* Phase 4: Jivant-Audio & Screen */
    if (token_matches(parser, name, "audio_play_pcm") || token_matches(parser, name, "dhvani_vagado") || token_matches(parser, name, "ધ્વનિ_વગાડો")) return 1;
    if (token_matches(parser, name, "vision_capture_screen") || token_matches(parser, name, "screen_chitra_lo") || token_matches(parser, name, "સ્ક્રીન_ચિત્ર_લો")) return 1;
    /* Phase 6: Chalachitra — Zero-UI Code-to-Blender 3D Animation Studio */
    if (token_matches(parser, name, "blender_scene_create") || token_matches(parser, name, "chalachitra_drashya_banavo") || token_matches(parser, name, "ચલચિત્ર_દ્રશ્ય_બનાવો")) return 1;
    if (token_matches(parser, name, "blender_add_object") || token_matches(parser, name, "chalachitra_vastu_umero") || token_matches(parser, name, "ચલચિત્ર_વસ્તુ_ઉમેરો")) return 1;
    if (token_matches(parser, name, "blender_animate_keyframe") || token_matches(parser, name, "chalachitra_gati_bindu") || token_matches(parser, name, "ચલચિત્ર_ગતિ_બિંદુ")) return 1;
    if (token_matches(parser, name, "blender_animate_preset") || token_matches(parser, name, "chalachitra_gati_nuskho") || token_matches(parser, name, "ચલચિત્ર_ગતિ_નુસખો")) return 1;
    if (token_matches(parser, name, "blender_camera_track") || token_matches(parser, name, "chalachitra_camera_set") || token_matches(parser, name, "ચલચિત્ર_કેમેરા_સેટ")) return 1;
    if (token_matches(parser, name, "blender_prompt_to_scene") || token_matches(parser, name, "chalachitra_vakya_drashya") || token_matches(parser, name, "ચલચિત્ર_વાક્ય_દ્રશ્ય")) return 1;
    if (token_matches(parser, name, "blender_export_script") || token_matches(parser, name, "chalachitra_script_nikas") || token_matches(parser, name, "ચલચિત્ર_સ્ક્રિપ્ટ_નિકાસ")) return 1;
    return 0;
}

/* === GujaratiLang v4.8.0: Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot Milestone === */
static int is_builtin_v48(Parser *parser, Token name)
{
    /* Phase 1: Veg-VM (Bytecode Compiler & Virtual Machine) */
    if (token_matches(parser, name, "vm_compile") || token_matches(parser, name, "veg_vm_sankalan") || token_matches(parser, name, "વેગ_વીએમ_સંકલન")) return 1;
    if (token_matches(parser, name, "vm_exec") || token_matches(parser, name, "veg_vm_chalavo") || token_matches(parser, name, "વેગ_વીએમ_ચલાવો")) return 1;
    if (token_matches(parser, name, "vm_benchmark") || token_matches(parser, name, "veg_vm_mapan") || token_matches(parser, name, "વેગ_વીએમ_માપન")) return 1;

    /* Phase 2: Jivant-Sarthi (Live Telemetry, Audio & Web HUD) */
    if (token_matches(parser, name, "sys_live_telemetry") || token_matches(parser, name, "tantra_jivant_mahiti") || token_matches(parser, name, "તંત્ર_જીવંત_માહિતી")) return 1;
    if (token_matches(parser, name, "audio_live_tone") || token_matches(parser, name, "dhwani_jivant_sur") || token_matches(parser, name, "ધ્વનિ_જીવંત_સુર")) return 1;
    if (token_matches(parser, name, "sarthi_hud_serve_step") || token_matches(parser, name, "sarthi_hud_seva") || token_matches(parser, name, "સારથી_એચયુડી_સેવા")) return 1;

    /* Phase 3: Satya-GGUF (Real Binary GGUF v3 Parser & Forward Pass) */
    if (token_matches(parser, name, "gguf_parse_binary") || token_matches(parser, name, "gguf_dvibhagi_vancho") || token_matches(parser, name, "જીજીયુએફ_દ્વિભાગી_વાંચો")) return 1;
    if (token_matches(parser, name, "gguf_write_synthetic") || token_matches(parser, name, "gguf_namuno_lakho") || token_matches(parser, name, "જીજીયુએફ_નમૂનો_લખો")) return 1;
    if (token_matches(parser, name, "gguf_run_forward") || token_matches(parser, name, "gguf_aagal_chalavo") || token_matches(parser, name, "જીજીયુએફ_આગળ_ચલાવો")) return 1;

    /* Phase 4: Vidya-IDE (Symbol Extraction & Project Test Suite) */
    if (token_matches(parser, name, "lsp_extract_symbols") || token_matches(parser, name, "vidya_chinha_shodho") || token_matches(parser, name, "વિદ્યા_ચિહ્ન_શોધો")) return 1;

    /* Phase 6: Vega-Doot (HPApiClient Acceleration, Protocol Probes & Offline AI Analyzer) */
    if (token_matches(parser, name, "api_pool_create") || token_matches(parser, name, "veg_doot_pool") || token_matches(parser, name, "વેગ_દૂત_પૂલ")) return 1;
    if (token_matches(parser, name, "api_request_exec") || token_matches(parser, name, "veg_doot_vinanti") || token_matches(parser, name, "વેગ_દૂત_વિનંતી")) return 1;
    if (token_matches(parser, name, "api_load_bench") || token_matches(parser, name, "veg_doot_bhar_mapan") || token_matches(parser, name, "વેગ_દૂત_ભાર_માપન")) return 1;
    if (token_matches(parser, name, "api_import_curl") || token_matches(parser, name, "veg_doot_curl_aayat") || token_matches(parser, name, "વેગ_દૂત_કર્લ_આયાત")) return 1;
    if (token_matches(parser, name, "api_import_openapi") || token_matches(parser, name, "veg_doot_openapi_aayat") || token_matches(parser, name, "વેગ_દૂત_ઓપનએપીઆઈ_આયાત")) return 1;
    if (token_matches(parser, name, "api_import_postman") || token_matches(parser, name, "veg_doot_postman_aayat") || token_matches(parser, name, "વેગ_દૂત_પોસ્ટમેન_આયાત")) return 1;
    if (token_matches(parser, name, "api_codegen") || token_matches(parser, name, "veg_doot_code_bnavo") || token_matches(parser, name, "વેગ_દૂત_કોડ_બનાવો")) return 1;
    if (token_matches(parser, name, "api_ws_probe") || token_matches(parser, name, "veg_doot_ws_tapas") || token_matches(parser, name, "વેગ_દૂત_ડબલ્યુએસ_તપાસ")) return 1;
    if (token_matches(parser, name, "api_sse_tap") || token_matches(parser, name, "veg_doot_sse_tapas") || token_matches(parser, name, "વેગ_દૂત_એસએસઈ_તપાસ")) return 1;
    if (token_matches(parser, name, "api_graphql_introspect") || token_matches(parser, name, "veg_doot_graphql_tapas") || token_matches(parser, name, "વેગ_દૂત_ગ્રાફક્યુએલ_તપાસ")) return 1;
    if (token_matches(parser, name, "api_mock_route") || token_matches(parser, name, "veg_doot_mock_rasto") || token_matches(parser, name, "વેગ_દૂત_મોક_રસ્તો")) return 1;
    if (token_matches(parser, name, "api_response_analyze") || token_matches(parser, name, "veg_doot_pratibhav_tapas") || token_matches(parser, name, "વેગ_દૂત_પ્રતિભાવ_તપાસ")) return 1;
    if (token_matches(parser, name, "api_response_diff") || token_matches(parser, name, "veg_doot_pratibhav_tafavat") || token_matches(parser, name, "વેગ_દૂત_પ્રતિભાવ_તફાવત")) return 1;

    return 0;
}

/* === GujaratiLang v4.7.0: Kosh, Doot, Vidya & S.A.R.T.H.I. Milestone === */
static int is_builtin_v47(Parser *parser, Token name)
{
    /* Phase 1: Vidya-LSP & Disk Scaffolding */
    if (token_matches(parser, name, "lsp_parse_diagnostics") || token_matches(parser, name, "vidya_tahas_tapas") || token_matches(parser, name, "વિદ્યા_તપાસ")) return 1;
    if (token_matches(parser, name, "lsp_hover_symbol") || token_matches(parser, name, "vidya_mahiti_darshao") || token_matches(parser, name, "વિદ્યા_માહિતી")) return 1;
    if (token_matches(parser, name, "lsp_complete_prefix") || token_matches(parser, name, "vidya_poorak_sujav") || token_matches(parser, name, "વિદ્યા_પૂરક_સૂચન")) return 1;
    if (token_matches(parser, name, "project_scaffold_write") || token_matches(parser, name, "yojana_rachna_lakho") || token_matches(parser, name, "યોજના_રચના_લખો")) return 1;
    if (token_matches(parser, name, "project_manifest_read") || token_matches(parser, name, "yojana_manifest_vancho") || token_matches(parser, name, "યોજના_મેનિફેસ્ટ_વાંચો")) return 1;

    /* Phase 2: Kosh-Prabandhak (Package Manager) */
    if (token_matches(parser, name, "pkg_manifest_parse") || token_matches(parser, name, "kosh_manifest_vancho") || token_matches(parser, name, "કોષ_મેનિફેસ્ટ_વાંચો")) return 1;
    if (token_matches(parser, name, "pkg_semver_satisfies") || token_matches(parser, name, "kosh_semver_tapas") || token_matches(parser, name, "કોષ_સેમવર_તપાસ")) return 1;
    if (token_matches(parser, name, "pkg_lockfile_generate") || token_matches(parser, name, "kosh_lock_bnavo") || token_matches(parser, name, "કોષ_લોક_બનાવો")) return 1;
    if (token_matches(parser, name, "pkg_checksum_verify") || token_matches(parser, name, "kosh_hash_tapas") || token_matches(parser, name, "કોષ_હેશ_તપાસ")) return 1;
    if (token_matches(parser, name, "pkg_resolve_graph") || token_matches(parser, name, "kosh_aashray_ukel") || token_matches(parser, name, "કોષ_આશ્રય_ઉકેલ")) return 1;

    /* Phase 3: Sukshma-Talim (On-Device LoRA & Quantized KV-Cache) */
    if (token_matches(parser, name, "lora_adapter_create") || token_matches(parser, name, "sukshma_lora_bnavo") || token_matches(parser, name, "સૂક્ષ્મ_લોરા_બનાવો")) return 1;
    if (token_matches(parser, name, "lora_forward_merge") || token_matches(parser, name, "sukshma_lora_jodo") || token_matches(parser, name, "સૂક્ષ્મ_લોરા_જોડો")) return 1;
    if (token_matches(parser, name, "lora_train_step") || token_matches(parser, name, "sukshma_lora_talim") || token_matches(parser, name, "સૂક્ષ્મ_લોરા_તાલીમ")) return 1;
    if (token_matches(parser, name, "kv_cache_quantize_q8") || token_matches(parser, name, "kv_sanchay_q8") || token_matches(parser, name, "કેવી_સંચય_q8")) return 1;
    if (token_matches(parser, name, "transformer_grammar_mask") || token_matches(parser, name, "smriti_vyakaran_mask") || token_matches(parser, name, "સ્મૃતિ_વ્યાકરણ_માસ્ક")) return 1;
    if (token_matches(parser, name, "llm_eval_perplexity") || token_matches(parser, name, "bhasha_perplexity_mapo") || token_matches(parser, name, "ભાષા_પરપ્લેક્સિટી_માપો")) return 1;

    /* Phase 4: Doot-Setu (Tool-Calling Agents & SSE Streaming Server) */
    if (token_matches(parser, name, "llm_sse_stream_chunk") || token_matches(parser, name, "doot_sse_khand") || token_matches(parser, name, "દૂત_એસએસઈ_ખંડ")) return 1;
    if (token_matches(parser, name, "agent_tool_bind") || token_matches(parser, name, "doot_sadhan_jodo") || token_matches(parser, name, "દૂત_સાધન_જોડો")) return 1;
    if (token_matches(parser, name, "agent_tool_dispatch") || token_matches(parser, name, "doot_sadhan_chalavo") || token_matches(parser, name, "દૂત_સાધન_ચલાવો")) return 1;
    if (token_matches(parser, name, "agent_memory_compact") || token_matches(parser, name, "doot_smriti_sankoch") || token_matches(parser, name, "દૂત_સ્મૃતિ_સંકોચ")) return 1;
    if (token_matches(parser, name, "vector_store_save") || token_matches(parser, name, "vector_sangrah_bachavo") || token_matches(parser, name, "વેક્ટર_સંગ્રહ_બચાવો")) return 1;
    if (token_matches(parser, name, "vector_store_load") || token_matches(parser, name, "vector_sangrah_lavo") || token_matches(parser, name, "વેક્ટર_સંગ્રહ_લાવો")) return 1;

    /* Phase 6: S.A.R.T.H.I. (Sovereign J.A.R.V.I.S.-Class Personal Intelligence) */
    if (token_matches(parser, name, "sarthi_goal_plan") || token_matches(parser, name, "sarthi_lakshya_yojana") || token_matches(parser, name, "સારથી_લક્ષ્ય_યોજના")) return 1;
    if (token_matches(parser, name, "sarthi_reflect_verify") || token_matches(parser, name, "sarthi_samiksha_tapas") || token_matches(parser, name, "સારથી_સમીક્ષા_તપાસ")) return 1;
    if (token_matches(parser, name, "sarthi_reason_hybrid") || token_matches(parser, name, "sarthi_sankar_tark") || token_matches(parser, name, "સારથી_સંકર_તર્ક")) return 1;
    if (token_matches(parser, name, "sarthi_memory_remember") || token_matches(parser, name, "sarthi_smriti_rakho") || token_matches(parser, name, "સારથી_સ્મૃતિ_રાખો")) return 1;
    if (token_matches(parser, name, "sarthi_memory_recall") || token_matches(parser, name, "sarthi_smriti_shodho") || token_matches(parser, name, "સારથી_સ્મૃતિ_શોધો")) return 1;
    if (token_matches(parser, name, "sarthi_habit_learn") || token_matches(parser, name, "sarthi_aadat_shikho") || token_matches(parser, name, "સારથી_આદત_શીખો")) return 1;
    if (token_matches(parser, name, "sarthi_os_dispatch") || token_matches(parser, name, "sarthi_tantra_karya") || token_matches(parser, name, "સારથી_તંત્ર_કાર્ય")) return 1;
    if (token_matches(parser, name, "sarthi_proactive_watch") || token_matches(parser, name, "sarthi_sakriya_najar") || token_matches(parser, name, "સારથી_સક્રિય_નજર")) return 1;
    if (token_matches(parser, name, "sarthi_policy_guard") || token_matches(parser, name, "sarthi_suraksha_kavach") || token_matches(parser, name, "સારથી_સુરક્ષા_કવચ")) return 1;
    if (token_matches(parser, name, "sarthi_hud_emit") || token_matches(parser, name, "sarthi_hud_pradarshan") || token_matches(parser, name, "સારથી_એચયુડી_દર્શાવો")) return 1;
    if (token_matches(parser, name, "sarthi_voice_listen") || token_matches(parser, name, "sarthi_avaj_sambhlo") || token_matches(parser, name, "સારથી_અવાજ_સાંભળો")) return 1;
    if (token_matches(parser, name, "sarthi_vision_context") || token_matches(parser, name, "sarthi_drishti_samaj") || token_matches(parser, name, "સારથી_દ્રષ્ટિ_સમજ")) return 1;
    if (token_matches(parser, name, "sarthi_speak_local") || token_matches(parser, name, "sarthi_boli_sambhlavo") || token_matches(parser, name, "સારથી_બોલી_સંભળાવો")) return 1;
    if (token_matches(parser, name, "sarthi_device_command") || token_matches(parser, name, "sarthi_upakaran_aadesh") || token_matches(parser, name, "સારથી_ઉપકરણ_આદેશ")) return 1;

    return 0;
}

/* === GujaratiLang v4.6.0: Bhasha & Smriti Milestone === */
static int is_builtin_v46(Parser *parser, Token name)
{
    /* Pillar 1: Smriti-Sutra (સ્મૃતિ-સૂત્ર) Local Transformer Architecture */
    if (token_matches(parser, name, "transformer_layer_create") || token_matches(parser, name, "smriti_layer_bnavo") || token_matches(parser, name, "ટ્રાન્સફોર્મર_સ્તર_શરૂ")) return 1;
    if (token_matches(parser, name, "transformer_rms_norm") || token_matches(parser, name, "smriti_rms_norm") || token_matches(parser, name, "ટ્રાન્સફોર્મર_આરએમએસ_નોર્મ")) return 1;
    if (token_matches(parser, name, "transformer_rope_embed") || token_matches(parser, name, "smriti_rope_sthiti") || token_matches(parser, name, "ટ્રાન્સફોર્મર_રોપ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "transformer_qkv_attention") || token_matches(parser, name, "smriti_dhyan_ganatari") || token_matches(parser, name, "ટ્રાન્સફોર્મર_ધ્યાન_ગણતરી")) return 1;
    if (token_matches(parser, name, "transformer_kv_cache_append") || token_matches(parser, name, "smriti_kv_sanchay") || token_matches(parser, name, "ટ્રાન્સફોર્મર_કેવી_સંચય")) return 1;
    if (token_matches(parser, name, "transformer_swiglu_forward") || token_matches(parser, name, "smriti_swiglu") || token_matches(parser, name, "ટ્રાન્સફોર્મર_સ્વિગ્લુ")) return 1;
    if (token_matches(parser, name, "transformer_sample_logits") || token_matches(parser, name, "smriti_token_pasand") || token_matches(parser, name, "ટ્રાન્સફોર્મર_ટોકન_પસંદગી")) return 1;

    /* Pillar 2: GGUF-Kosh (જીજીયુએફ-કોષ) Quantized Binary Weights & GEMV */
    if (token_matches(parser, name, "gguf_open") || token_matches(parser, name, "gguf_kholo") || token_matches(parser, name, "જીજીયુએફ_ખોલો")) return 1;
    if (token_matches(parser, name, "gguf_tensor_info") || token_matches(parser, name, "gguf_tensor_mahiti") || token_matches(parser, name, "જીજીયુએફ_ટેન્સર_માહિતી")) return 1;
    if (token_matches(parser, name, "quant_q4_0_decode") || token_matches(parser, name, "quant_q4_decode") || token_matches(parser, name, "ક્વોન્ટ_q4_0_ડીકોડ")) return 1;
    if (token_matches(parser, name, "quant_q8_0_decode") || token_matches(parser, name, "quant_q8_decode") || token_matches(parser, name, "ક્વોન્ટ_q8_0_ડીકોડ")) return 1;
    if (token_matches(parser, name, "quant_gemv_q4") || token_matches(parser, name, "quant_q4_gunakar") || token_matches(parser, name, "ક્વોન્ટ_ગુણાકાર_q4")) return 1;
    if (token_matches(parser, name, "quant_gemv_q8") || token_matches(parser, name, "quant_q8_gunakar") || token_matches(parser, name, "ક્વોન્ટ_ગુણાકાર_q8")) return 1;

    /* Pillar 3: Bhasha-Bodh (ભાષા-બોધ) BPE Tokenizer & Chat Templates */
    if (token_matches(parser, name, "bpe_tokenizer_create") || token_matches(parser, name, "bpe_tokenizer_sharu") || token_matches(parser, name, "બીપીઇ_ટોકનાઇઝર_શરૂ")) return 1;
    if (token_matches(parser, name, "bpe_token_to_id") || token_matches(parser, name, "bpe_token_kramank") || token_matches(parser, name, "બીપીઇ_ટોકન_ક્રમાંક")) return 1;
    if (token_matches(parser, name, "bpe_id_to_token") || token_matches(parser, name, "bpe_kramank_token") || token_matches(parser, name, "બીપીઇ_ક્રમાંક_ટોકન")) return 1;
    if (token_matches(parser, name, "bpe_encode") || token_matches(parser, name, "bpe_shabd_encode") || token_matches(parser, name, "બીપીઇ_એન્કોડ")) return 1;
    if (token_matches(parser, name, "bpe_decode") || token_matches(parser, name, "bpe_shabd_decode") || token_matches(parser, name, "બીપીઇ_ડીકોડ")) return 1;
    if (token_matches(parser, name, "bpe_special_tokens") || token_matches(parser, name, "bpe_vishesh_token") || token_matches(parser, name, "બીપીઇ_વિશેષ_ટોકન")) return 1;
    if (token_matches(parser, name, "chat_template_format") || token_matches(parser, name, "sanvad_namuno_format") || token_matches(parser, name, "સંવાદ_નમૂનો_ફોર્મેટ")) return 1;

    /* Pillar 4: Smriti-Jaal (સ્મૃતિ-જાળ) Embedded Vector Database & Offline RAG */
    if (token_matches(parser, name, "vector_index_create") || token_matches(parser, name, "vector_index_sharu") || token_matches(parser, name, "વેક્ટર_ઈન્ડેક્સ_શરૂ")) return 1;
    if (token_matches(parser, name, "vector_insert") || token_matches(parser, name, "vector_umero") || token_matches(parser, name, "વેક્ટર_ઉમેરો")) return 1;
    if (token_matches(parser, name, "vector_cosine_similarity") || token_matches(parser, name, "vector_cosine_samanta") || token_matches(parser, name, "વેક્ટર_કોસાઇન_સમાનતા")) return 1;
    if (token_matches(parser, name, "vector_knn_search") || token_matches(parser, name, "vector_shodh_knn") || token_matches(parser, name, "વેક્ટર_કેએનએન_શોધ")) return 1;
    if (token_matches(parser, name, "vector_hnsw_index") || token_matches(parser, name, "vector_hnsw_bnavo") || token_matches(parser, name, "વેક્ટર_એચએનએસડબલ્યુ")) return 1;
    if (token_matches(parser, name, "rag_synthesize_prompt") || token_matches(parser, name, "rag_sandarbh_jodan") || token_matches(parser, name, "આરએજી_સંદર્ભ_જોડાણ")) return 1;

    return 0;
}

/* === GujaratiLang v4.6.0: Yantra-Bodh, Gyaan & Rachana Milestone === */
static int is_builtin_v45(Parser *parser, Token name)
{
    /* Pillar 1: Beej-Ganit (બીજ-ગણિત) Symbolic CAS & Calculus */
    if (token_matches(parser, name, "cas_expr_parse") || token_matches(parser, name, "beej_expression_parse") || token_matches(parser, name, "બીજ_સમીકરણ_વાંચો")) return 1;
    if (token_matches(parser, name, "cas_simplify") || token_matches(parser, name, "beej_saral") || token_matches(parser, name, "બીજ_સરળ")) return 1;
    if (token_matches(parser, name, "cas_diff") || token_matches(parser, name, "beej_vikalan") || token_matches(parser, name, "બીજ_વિકલન")) return 1;
    if (token_matches(parser, name, "cas_integrate_poly") || token_matches(parser, name, "beej_sankalan") || token_matches(parser, name, "બીજ_સંકલન")) return 1;
    if (token_matches(parser, name, "cas_eval") || token_matches(parser, name, "beej_mulyankan") || token_matches(parser, name, "બીજ_મૂલ્યાંકન")) return 1;
    if (token_matches(parser, name, "cas_taylor_series") || token_matches(parser, name, "beej_taylor_shreni") || token_matches(parser, name, "બીજ_ટેલર_શ્રેણી")) return 1;
    if (token_matches(parser, name, "cas_poly_roots_approx") || token_matches(parser, name, "beej_mool_shodh") || token_matches(parser, name, "બીજ_મૂળ_શોધો")) return 1;

    /* Pillar 2: Gyaan-Jaal (જ્ઞાન-જાળ) Semantic Knowledge Graphs & RDF */
    if (token_matches(parser, name, "graph_triple_store_create") || token_matches(parser, name, "gyaan_sangrah_bnavo") || token_matches(parser, name, "જ્ઞાન_સંગ્રહ_બનાવો")) return 1;
    if (token_matches(parser, name, "graph_triple_insert") || token_matches(parser, name, "gyaan_triple_umero") || token_matches(parser, name, "જ્ઞાન_ત્રિપુટી_ઉમેરો")) return 1;
    if (token_matches(parser, name, "graph_pattern_match") || token_matches(parser, name, "gyaan_tarah_shodh") || token_matches(parser, name, "જ્ઞાન_તરાહ_શોધો")) return 1;
    if (token_matches(parser, name, "graph_reachability_bfs") || token_matches(parser, name, "gyaan_pahoch_shodh") || token_matches(parser, name, "જ્ઞાન_પહોંચ_શોધો")) return 1;
    if (token_matches(parser, name, "graph_transitive_closure") || token_matches(parser, name, "gyaan_anuvritti_jaal") || token_matches(parser, name, "જ્ઞાન_અનુવૃત્તિ_જાળ")) return 1;
    if (token_matches(parser, name, "graph_export_turtle") || token_matches(parser, name, "gyaan_turtle_nikas") || token_matches(parser, name, "જ્ઞાન_ટર્ટલ_નિકાસ")) return 1;

    /* Pillar 3: Anuman-Nyay (અનુમાન-ન્યાય) Automated Theorem Prover & SAT */
    if (token_matches(parser, name, "prover_clause_create") || token_matches(parser, name, "nyay_khand_bnavo") || token_matches(parser, name, "ન્યાય_ખંડ_બનાવો")) return 1;
    if (token_matches(parser, name, "prover_unify_terms") || token_matches(parser, name, "nyay_ekikaran") || token_matches(parser, name, "ન્યાય_એકીકરણ")) return 1;
    if (token_matches(parser, name, "prover_resolve_clauses") || token_matches(parser, name, "nyay_khand_sankalp") || token_matches(parser, name, "ન્યાય_ખંડ_સંકલ્પ")) return 1;
    if (token_matches(parser, name, "prover_dpll_sat") || token_matches(parser, name, "nyay_sat_ukel") || token_matches(parser, name, "ન્યાય_સેટ_ઉકેલ")) return 1;
    if (token_matches(parser, name, "prover_to_cnf") || token_matches(parser, name, "nyay_cnf_rupantar") || token_matches(parser, name, "ન્યાય_સીએનએફ_રૂપાંતર")) return 1;
    if (token_matches(parser, name, "prover_entailment_check") || token_matches(parser, name, "nyay_tark_tapas") || token_matches(parser, name, "ન્યાય_તર્ક_તપાસ")) return 1;
    if (token_matches(parser, name, "prover_horn_forward_chain") || token_matches(parser, name, "nyay_aagal_shrunkhala") || token_matches(parser, name, "ન્યાય_આગળ_શૃંખલા")) return 1;

    /* Pillar 4: Kosh-Gati (કોષ-ગતિ) Columnar Arrow Memory & IPC */
    if (token_matches(parser, name, "arrow_schema_create") || token_matches(parser, name, "kosh_schema_bnavo") || token_matches(parser, name, "કોષ_નમૂનો_બનાવો")) return 1;
    if (token_matches(parser, name, "arrow_column_create") || token_matches(parser, name, "kosh_stambh_bnavo") || token_matches(parser, name, "કોષ_સ્તંભ_બનાવો")) return 1;
    if (token_matches(parser, name, "arrow_record_batch_create") || token_matches(parser, name, "kosh_batch_bnavo") || token_matches(parser, name, "કોષ_બેચ_બનાવો")) return 1;
    if (token_matches(parser, name, "arrow_compress_rle") || token_matches(parser, name, "kosh_rle_sankoch") || token_matches(parser, name, "કોષ_આરએલઈ_સંકોચ")) return 1;
    if (token_matches(parser, name, "arrow_dictionary_encode") || token_matches(parser, name, "kosh_kosh_encode") || token_matches(parser, name, "કોષ_શબ્દકોષ_એનકોડ")) return 1;
    if (token_matches(parser, name, "arrow_ipc_stream_serialize") || token_matches(parser, name, "kosh_ipc_stream") || token_matches(parser, name, "કોષ_આઈપીસી_પ્રવાહ")) return 1;

    /* Pillar 5: Shilp-Setu & Rachana Templates (Web, Desktop, Android) */
    /* Part A: Web */
    if (token_matches(parser, name, "web_server_scaffold") || token_matches(parser, name, "web_server_bnavo") || token_matches(parser, name, "વેબ_સર્વર_બનાવો")) return 1;
    if (token_matches(parser, name, "web_router_create") || token_matches(parser, name, "web_router_bnavo") || token_matches(parser, name, "વેબ_રૂટર_બનાવો")) return 1;
    if (token_matches(parser, name, "web_api_endpoint") || token_matches(parser, name, "web_api_nodho") || token_matches(parser, name, "વેબ_એપીઆઈ_નોંધો")) return 1;
    if (token_matches(parser, name, "web_static_serve") || token_matches(parser, name, "web_static_seva") || token_matches(parser, name, "વેબ_સ્થિર_સેવા")) return 1;
    if (token_matches(parser, name, "web_ws_upgrade") || token_matches(parser, name, "web_ws_upgrade_shodh") || token_matches(parser, name, "વેબ_સોકેટ_અપગ્રેડ")) return 1;
    if (token_matches(parser, name, "web_template_render") || token_matches(parser, name, "web_template_chitra") || token_matches(parser, name, "વેબ_ટેમ્પલેટ_રેન્ડર")) return 1;

    /* Part B: Desktop */
    if (token_matches(parser, name, "desktop_window_scaffold") || token_matches(parser, name, "desktop_window_bnavo") || token_matches(parser, name, "ડેસ્કટોપ_વિન્ડો_બનાવો")) return 1;
    if (token_matches(parser, name, "desktop_menu_create") || token_matches(parser, name, "desktop_menu_bnavo") || token_matches(parser, name, "ડેસ્કટોપ_મેનુ_બનાવો")) return 1;
    if (token_matches(parser, name, "desktop_canvas_init") || token_matches(parser, name, "desktop_canvas_bnavo") || token_matches(parser, name, "ડેસ્કટોપ_કેનવાસ_બનાવો")) return 1;
    if (token_matches(parser, name, "desktop_widget_tree") || token_matches(parser, name, "desktop_widget_vruksh") || token_matches(parser, name, "ડેસ્કટોપ_વિજેટ_વૃક્ષ")) return 1;
    if (token_matches(parser, name, "desktop_dispatch_async") || token_matches(parser, name, "desktop_kary_moklo") || token_matches(parser, name, "ડેસ્કટોપ_કાર્ય_મોકલો")) return 1;
    if (token_matches(parser, name, "desktop_dialog_file") || token_matches(parser, name, "desktop_dialog_pasand") || token_matches(parser, name, "ડેસ્કટોપ_સંવાદ_ફાઈલ")) return 1;

    /* Part C: Android */
    if (token_matches(parser, name, "android_app_scaffold") || token_matches(parser, name, "android_app_bnavo") || token_matches(parser, name, "એન્ડ્રોઇડ_એપ_બનાવો")) return 1;
    if (token_matches(parser, name, "android_input_poll") || token_matches(parser, name, "android_input_tapas") || token_matches(parser, name, "એન્ડ્રોઇડ_ઇનપુટ_તપાસ")) return 1;
    if (token_matches(parser, name, "android_asset_read") || token_matches(parser, name, "android_sampatti_vancho") || token_matches(parser, name, "એન્ડ્રોઇડ_સંપત્તિ_વાંચો")) return 1;
    if (token_matches(parser, name, "android_storage_dir") || token_matches(parser, name, "android_sangrah_marg") || token_matches(parser, name, "એન્ડ્રોઇડ_સંગ્રહ_માર્ગ")) return 1;
    if (token_matches(parser, name, "android_manifest_generate") || token_matches(parser, name, "android_manifest_bnavo") || token_matches(parser, name, "એન્ડ્રોઇડ_મેનિફેસ્ટ_બનાવો")) return 1;

    return 0;
}

static int is_builtin_v44(Parser *parser, Token name)
{
    /* === GujaratiLang v4.6.0: Chitra & Dhvani Milestone === */
    /* Pillar 1: Tarang (તરંગ-ગણિત) Digital Signal Processing & Wavelets */
    if (token_matches(parser, name, "dsp_fft_radix2")) return 1;
    if (token_matches(parser, name, "tarang_fft")) return 1;
    if (token_matches(parser, name, "તરંગ_એફએફટી")) return 1;

    if (token_matches(parser, name, "dsp_ifft_radix2")) return 1;
    if (token_matches(parser, name, "tarang_ifft")) return 1;
    if (token_matches(parser, name, "તરંગ_આઇએફએફટી")) return 1;

    if (token_matches(parser, name, "dsp_power_spectrum")) return 1;
    if (token_matches(parser, name, "tarang_shakti_spectrum")) return 1;
    if (token_matches(parser, name, "તરંગ_શક્તિ_સ્પેક્ટ્રમ")) return 1;

    if (token_matches(parser, name, "dsp_filter_butterworth")) return 1;
    if (token_matches(parser, name, "tarang_filter_butterworth")) return 1;
    if (token_matches(parser, name, "તરંગ_ફિલ્ટર_બટરવર્થ")) return 1;

    if (token_matches(parser, name, "dsp_biquad_apply")) return 1;
    if (token_matches(parser, name, "tarang_biquad_lagavo")) return 1;
    if (token_matches(parser, name, "તરંગ_બાયક્વાડ_લગાવો")) return 1;

    if (token_matches(parser, name, "dsp_dwt_haar_step")) return 1;
    if (token_matches(parser, name, "tarang_dwt_haar")) return 1;
    if (token_matches(parser, name, "તરંગ_ડીડબલ્યુટી_હાર")) return 1;

    if (token_matches(parser, name, "dsp_convolution_1d")) return 1;
    if (token_matches(parser, name, "tarang_sanvalan")) return 1;
    if (token_matches(parser, name, "તરંગ_સંવલન")) return 1;

    /* Pillar 2: Chitra (ચિત્ર-પ્રક્રિયા) Advanced Computer Vision */
    if (token_matches(parser, name, "vision_gaussian_blur")) return 1;
    if (token_matches(parser, name, "chitra_gaussian_blur")) return 1;
    if (token_matches(parser, name, "ચિત્ર_ગોસિયન_બ્લર")) return 1;

    if (token_matches(parser, name, "vision_sobel_gradients")) return 1;
    if (token_matches(parser, name, "chitra_sobel_dhal")) return 1;
    if (token_matches(parser, name, "ચિત્ર_સોબેલ_ઢાળ")) return 1;

    if (token_matches(parser, name, "vision_canny_edge")) return 1;
    if (token_matches(parser, name, "chitra_canny_kinari")) return 1;
    if (token_matches(parser, name, "ચિત્ર_કેની_કિનારી")) return 1;

    if (token_matches(parser, name, "vision_hough_lines")) return 1;
    if (token_matches(parser, name, "chitra_hough_rekha")) return 1;
    if (token_matches(parser, name, "ચિત્ર_હોફ_રેખા")) return 1;

    if (token_matches(parser, name, "vision_harris_corners")) return 1;
    if (token_matches(parser, name, "chitra_harris_khuna")) return 1;
    if (token_matches(parser, name, "ચિત્ર_હેરીસ_ખૂણા")) return 1;

    if (token_matches(parser, name, "vision_fast_keypoints")) return 1;
    if (token_matches(parser, name, "chitra_fast_bindu")) return 1;
    if (token_matches(parser, name, "ચિત્ર_ફાસ્ટ_બિંદુ")) return 1;

    /* Pillar 3: Dhwani (ધ્વનિ-સંગીત) Sound Synthesis Engine */
    if (token_matches(parser, name, "synth_oscillator_generate")) return 1;
    if (token_matches(parser, name, "dhwani_oscillator_bnavo")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_ઓસિલેટર_બનાવો")) return 1;

    if (token_matches(parser, name, "synth_adsr_envelope")) return 1;
    if (token_matches(parser, name, "dhwani_adsr_envelope")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_એડીએસઆર_એન્વેલોપ")) return 1;

    if (token_matches(parser, name, "synth_fm_modulate")) return 1;
    if (token_matches(parser, name, "dhwani_fm_modulate")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_એફએમ_મોડ્યુલેટ")) return 1;

    if (token_matches(parser, name, "synth_chord_compose")) return 1;
    if (token_matches(parser, name, "dhwani_sur_sangam")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_સુર_સંગમ")) return 1;

    if (token_matches(parser, name, "synth_convolution_reverb")) return 1;
    if (token_matches(parser, name, "dhwani_padgho_reverb")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_પડઘો_રીવર્બ")) return 1;

    if (token_matches(parser, name, "synth_wav_write")) return 1;
    if (token_matches(parser, name, "dhwani_wav_lakho")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_વેવ_લખો")) return 1;

    if (token_matches(parser, name, "synth_wav_read")) return 1;
    if (token_matches(parser, name, "dhwani_wav_vancho")) return 1;
    if (token_matches(parser, name, "ધ્વનિ_વેવ_વાંચો")) return 1;

    /* Pillar 4: Bhasha-Dhvani (ભાષા-ધ્વનિ) Speech Processing & MFCC */
    if (token_matches(parser, name, "speech_preemphasis")) return 1;
    if (token_matches(parser, name, "bhasha_purva_jorkari")) return 1;
    if (token_matches(parser, name, "ભાષા_પૂર્વ_જોરકારી")) return 1;

    if (token_matches(parser, name, "speech_hamming_window")) return 1;
    if (token_matches(parser, name, "bhasha_hamming_jharokho")) return 1;
    if (token_matches(parser, name, "ભાષા_હેમિંગ_ઝરૂખો")) return 1;

    if (token_matches(parser, name, "speech_mel_filterbank")) return 1;
    if (token_matches(parser, name, "bhasha_mel_filterbank")) return 1;
    if (token_matches(parser, name, "ભાષા_મેલ_ફિલ્ટરબેંક")) return 1;

    if (token_matches(parser, name, "speech_mfcc_extract")) return 1;
    if (token_matches(parser, name, "bhasha_mfcc_nikas")) return 1;
    if (token_matches(parser, name, "ભાષા_એમએફસીસી_નિકાસ")) return 1;

    if (token_matches(parser, name, "speech_dtw_distance")) return 1;
    if (token_matches(parser, name, "bhasha_dtw_antar")) return 1;
    if (token_matches(parser, name, "ભાષા_ડીટીડબલ્યુ_અંતર")) return 1;

    if (token_matches(parser, name, "speech_zero_crossing_rate")) return 1;
    if (token_matches(parser, name, "bhasha_shunya_chhed_dar")) return 1;
    if (token_matches(parser, name, "ભાષા_શૂન્ય_છેદ_દર")) return 1;

    return 0;
}

static int is_builtin_v43(Parser *parser, Token name)
{
    /* === GujaratiLang v4.6.0: Samudra & Hava Milestone === */
    /* Pillar 1: Vatavaran (વાતાવરણ-ગતિ) Numerical Weather Prediction & Primitive Equations */
    if (token_matches(parser, name, "coriolis_parameter")) return 1;
    if (token_matches(parser, name, "coriolis_ganatri")) return 1;
    if (token_matches(parser, name, "કોરિઓલિસ_ગણતરી")) return 1;
    if (token_matches(parser, name, "geostrophic_wind")) return 1;
    if (token_matches(parser, name, "bhu_veg_pavan")) return 1;
    if (token_matches(parser, name, "ભૂવેગ_પવન")) return 1;
    if (token_matches(parser, name, "hypsometric_thickness")) return 1;
    if (token_matches(parser, name, "hava_daban_unchai")) return 1;
    if (token_matches(parser, name, "દબાણ_ઊંચાઈ_ગણતરી")) return 1;
    if (token_matches(parser, name, "nwp_grid_create")) return 1;
    if (token_matches(parser, name, "hava_grid_bnavo")) return 1;
    if (token_matches(parser, name, "હવામાન_જાળી_બનાવો")) return 1;
    if (token_matches(parser, name, "nwp_advect_step")) return 1;
    if (token_matches(parser, name, "hava_vahak_paglu")) return 1;
    if (token_matches(parser, name, "હવામાન_પ્રવાહ_પગલું")) return 1;
    if (token_matches(parser, name, "potential_temperature")) return 1;
    if (token_matches(parser, name, "samarthya_tapman")) return 1;
    if (token_matches(parser, name, "સામર્થ્ય_તાપમાન")) return 1;
    if (token_matches(parser, name, "relative_humidity_calc")) return 1;
    if (token_matches(parser, name, "bhej_praman")) return 1;
    if (token_matches(parser, name, "ભેજ_પ્રમાણ")) return 1;

    /* Pillar 2: Samudra (સમુદ્ર-તરંગ) Physical Oceanography & Tidal Harmonics */
    if (token_matches(parser, name, "tide_harmonic_predict")) return 1;
    if (token_matches(parser, name, "bharti_tarang_aagahi")) return 1;
    if (token_matches(parser, name, "ભરતી_તરંગ_આગાહી")) return 1;
    if (token_matches(parser, name, "ekman_spiral_current")) return 1;
    if (token_matches(parser, name, "ekman_pravah_veg")) return 1;
    if (token_matches(parser, name, "એકમેન_પ્રવાહ_વેગ")) return 1;
    if (token_matches(parser, name, "seawater_density")) return 1;
    if (token_matches(parser, name, "samudra_pani_ghanata")) return 1;
    if (token_matches(parser, name, "દરિયાઈ_પાણી_ઘનતા")) return 1;
    if (token_matches(parser, name, "thermocline_depth_detect")) return 1;
    if (token_matches(parser, name, "ushna_sthar_shodh")) return 1;
    if (token_matches(parser, name, "ઉષ્ણતા_સ્તર_શોધ")) return 1;
    if (token_matches(parser, name, "tsunami_wave_speed")) return 1;
    if (token_matches(parser, name, "tsunami_tarang_veg")) return 1;
    if (token_matches(parser, name, "સુનામી_તરંગ_વેગ")) return 1;
    if (token_matches(parser, name, "ocean_sound_speed")) return 1;
    if (token_matches(parser, name, "samudra_dhvani_veg")) return 1;
    if (token_matches(parser, name, "દરિયાઈ_ધ્વનિ_વેગ")) return 1;

    /* Pillar 3: Bhukamp (ભૂકંપ-તરંગ) Seismic Wave Propagation & Epicenter Triangulation */
    if (token_matches(parser, name, "seismic_velocity_model")) return 1;
    if (token_matches(parser, name, "bhukamp_veg_model")) return 1;
    if (token_matches(parser, name, "ભૂકંપ_વેગ_મોડેલ")) return 1;
    if (token_matches(parser, name, "seismic_travel_time")) return 1;
    if (token_matches(parser, name, "tarang_pohchva_samay")) return 1;
    if (token_matches(parser, name, "તરંગ_પહોંચવા_સમય")) return 1;
    if (token_matches(parser, name, "epicenter_triangulate")) return 1;
    if (token_matches(parser, name, "kendrabindu_triangulation")) return 1;
    if (token_matches(parser, name, "કેન્દ્રબિંદુ_શોધ")) return 1;
    if (token_matches(parser, name, "earthquake_magnitude_mw")) return 1;
    if (token_matches(parser, name, "bhukamp_tivrata_mw")) return 1;
    if (token_matches(parser, name, "ભૂકંપ_તીવ્રતા_ગણતરી")) return 1;
    if (token_matches(parser, name, "seismic_fdtd_grid_create")) return 1;
    if (token_matches(parser, name, "tarang_jaly_bnavo")) return 1;
    if (token_matches(parser, name, "તરંગ_જાળી_બનાવો")) return 1;
    if (token_matches(parser, name, "seismic_fdtd_step")) return 1;
    if (token_matches(parser, name, "tarang_prasar_paglu")) return 1;
    if (token_matches(parser, name, "તરંગ_પ્રસાર_પગલું")) return 1;
    if (token_matches(parser, name, "richter_attenuation")) return 1;
    if (token_matches(parser, name, "richter_mapan")) return 1;
    if (token_matches(parser, name, "રિક્ટર_માપન")) return 1;

    /* Pillar 4: Jal-Vayu (જળવાયુ-ચક્ર) Hydrological Cycle & Climate Radiative Balance */
    if (token_matches(parser, name, "evapotranspiration_penman")) return 1;
    if (token_matches(parser, name, "bhavibhavan_ganatri")) return 1;
    if (token_matches(parser, name, "બાષ્પીભવન_ગણતરી")) return 1;
    if (token_matches(parser, name, "climate_energy_balance")) return 1;
    if (token_matches(parser, name, "urja_santulan_tapman")) return 1;
    if (token_matches(parser, name, "ઊર્જા_સંતુલન_તાપમાન")) return 1;
    if (token_matches(parser, name, "runoff_curve_number")) return 1;
    if (token_matches(parser, name, "pani_pravah_ganatri")) return 1;
    if (token_matches(parser, name, "પાણી_પ્રવાહ_ગણતરી")) return 1;
    if (token_matches(parser, name, "carbon_box_cycle")) return 1;
    if (token_matches(parser, name, "carbon_chakra_santulan")) return 1;
    if (token_matches(parser, name, "કાર્બન_ચક્ર_સંતુલન")) return 1;

    return 0;
}

static int is_builtin_v42(Parser *parser, Token name)
{
    /* === GujaratiLang v4.2.0: Parmanu & Shakti Milestone === */
    /* Pillar 1: Parmanu (પરમાણુ) Pure C99 Quantum Circuit Simulator */
    if (token_matches(parser, name, "quantum_circuit_create")) return 1;
    if (token_matches(parser, name, "quantum_circuit_bnavo")) return 1;
    if (token_matches(parser, name, "ક્વોન્ટમ_સર્કિટ_બનાવો")) return 1;
    if (token_matches(parser, name, "quantum_gate_apply")) return 1;
    if (token_matches(parser, name, "quantum_gate_lagavo")) return 1;
    if (token_matches(parser, name, "ક્વોન્ટમ_ગેટ_લગાવો")) return 1;
    if (token_matches(parser, name, "quantum_statevector")) return 1;
    if (token_matches(parser, name, "quantum_stithi")) return 1;
    if (token_matches(parser, name, "ક્વોન્ટમ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "quantum_measure")) return 1;
    if (token_matches(parser, name, "quantum_mapan")) return 1;
    if (token_matches(parser, name, "ક્વોન્ટમ_માપન")) return 1;
    if (token_matches(parser, name, "quantum_bell_state")) return 1;
    if (token_matches(parser, name, "quantum_bell_stithi")) return 1;
    if (token_matches(parser, name, "ક્વોન્ટમ_બેલ_સ્થિતિ")) return 1;
    if (token_matches(parser, name, "quantum_entropy")) return 1;
    if (token_matches(parser, name, "quantum_entropy_ganatri")) return 1;
    if (token_matches(parser, name, "ક્વોન્ટમ_એન્ટ્રોપી")) return 1;

    /* Pillar 2: Gati-SIMD (ગતિ-વેક્ટર) High-Throughput SIMD Vectorization */
    if (token_matches(parser, name, "simd_vector_create")) return 1;
    if (token_matches(parser, name, "simd_vector_bnavo")) return 1;
    if (token_matches(parser, name, "વેક્ટર_બનાવો")) return 1;
    if (token_matches(parser, name, "simd_vector_add")) return 1;
    if (token_matches(parser, name, "simd_vector_sarvalo")) return 1;
    if (token_matches(parser, name, "વેક્ટર_સરવાળો")) return 1;
    if (token_matches(parser, name, "simd_vector_dot")) return 1;
    if (token_matches(parser, name, "simd_vector_bindu")) return 1;
    if (token_matches(parser, name, "વેક્ટર_બિંદુ")) return 1;
    if (token_matches(parser, name, "simd_vector_scale")) return 1;
    if (token_matches(parser, name, "simd_vector_guno")) return 1;
    if (token_matches(parser, name, "વેક્ટર_ગુણો")) return 1;
    if (token_matches(parser, name, "simd_vector_norm")) return 1;
    if (token_matches(parser, name, "simd_vector_man")) return 1;
    if (token_matches(parser, name, "વેક્ટર_માન")) return 1;
    if (token_matches(parser, name, "simd_parallel_reduce")) return 1;
    if (token_matches(parser, name, "simd_parallel_sankalan")) return 1;
    if (token_matches(parser, name, "વેક્ટર_સંકલન")) return 1;

    /* Pillar 3: Shakti-Grid (શક્તિ-ગ્રીડ) Smart Power Grid Dynamics */
    if (token_matches(parser, name, "grid_power_flow_solve")) return 1;
    if (token_matches(parser, name, "grid_pravah_ukel")) return 1;
    if (token_matches(parser, name, "ગ્રીડ_પ્રવાહ_ઉકેલ")) return 1;
    if (token_matches(parser, name, "battery_soc_update")) return 1;
    if (token_matches(parser, name, "battery_soc_ganatri")) return 1;
    if (token_matches(parser, name, "બેટરી_ચાર્જ_ગણતરી")) return 1;
    if (token_matches(parser, name, "solar_irradiance_calc")) return 1;
    if (token_matches(parser, name, "surya_urja_ganatri")) return 1;
    if (token_matches(parser, name, "સૂર્ય_ઊર્જા_ગણતરી")) return 1;
    if (token_matches(parser, name, "microgrid_balance_load")) return 1;
    if (token_matches(parser, name, "microgrid_santulan")) return 1;
    if (token_matches(parser, name, "માઈક્રોગ્રીડ_સંતુલન")) return 1;
    if (token_matches(parser, name, "grid_frequency_droop")) return 1;
    if (token_matches(parser, name, "grid_droop_ganatri")) return 1;
    if (token_matches(parser, name, "ગ્રીડ_આવૃત્તિ_નિયંત્રણ")) return 1;
    if (token_matches(parser, name, "grid_carbon_intensity")) return 1;
    if (token_matches(parser, name, "grid_carbon_ganatri")) return 1;
    if (token_matches(parser, name, "કાર્બન_તીવ્રતા")) return 1;

    /* Pillar 4: Taral (તરલ) Computational Fluid Dynamics & Lattice Boltzmann */
    if (token_matches(parser, name, "lbm_lattice_create")) return 1;
    if (token_matches(parser, name, "lbm_lattice_bnavo")) return 1;
    if (token_matches(parser, name, "પ્રવાહી_જાળી_બનાવો")) return 1;
    if (token_matches(parser, name, "lbm_collide_and_stream")) return 1;
    if (token_matches(parser, name, "lbm_takrav_pravah")) return 1;
    if (token_matches(parser, name, "પ્રવાહી_ટકરાવ_પ્રવાહ")) return 1;
    if (token_matches(parser, name, "lbm_boundary_bounceback")) return 1;
    if (token_matches(parser, name, "lbm_deval_badlo")) return 1;
    if (token_matches(parser, name, "પ્રવાહી_દીવાલ_બાઉન્સ")) return 1;
    if (token_matches(parser, name, "lbm_velocity_field")) return 1;
    if (token_matches(parser, name, "lbm_veg_kshetra")) return 1;
    if (token_matches(parser, name, "પ્રવાહી_વેગ_ક્ષેત્ર")) return 1;
    if (token_matches(parser, name, "lbm_reynolds_number")) return 1;
    if (token_matches(parser, name, "lbm_reynolds_ganatri")) return 1;
    if (token_matches(parser, name, "રેનોલ્ડ્સ_સંખ્યા")) return 1;

    return 0;
}

static int is_builtin_v41(Parser *parser, Token name)
{
    /* === GujaratiLang v4.2.0: Brahmand & Antariksh Milestone === */
    /* Pillar 1: Brahmand (બ્રહ્માંડ) Pure C99 Autodiff & Tensor Engine */
    if (token_matches(parser, name, "tensor_create")) return 1;
    if (token_matches(parser, name, "tensor_bnavo")) return 1;
    if (token_matches(parser, name, "ટેન્સર_બનાવો")) return 1;
    if (token_matches(parser, name, "tensor_matmul")) return 1;
    if (token_matches(parser, name, "tensor_gunakar")) return 1;
    if (token_matches(parser, name, "ટેન્સર_ગુણાકાર")) return 1;
    if (token_matches(parser, name, "tensor_backward")) return 1;
    if (token_matches(parser, name, "tensor_pachhad")) return 1;
    if (token_matches(parser, name, "ટેન્સર_પાછળ")) return 1;
    if (token_matches(parser, name, "tensor_grad")) return 1;
    if (token_matches(parser, name, "tensor_dhal")) return 1;
    if (token_matches(parser, name, "ટેન્સર_ઢાળ")) return 1;
    if (token_matches(parser, name, "nn_dense")) return 1;
    if (token_matches(parser, name, "nn_sthar_ghat")) return 1;
    if (token_matches(parser, name, "ચેતાતંત્ર_સ્તર")) return 1;
    if (token_matches(parser, name, "nn_forward")) return 1;
    if (token_matches(parser, name, "nn_aagal")) return 1;
    if (token_matches(parser, name, "ચેતાતંત્ર_આગળ")) return 1;
    if (token_matches(parser, name, "nn_train_step")) return 1;
    if (token_matches(parser, name, "nn_talim_paglu")) return 1;
    if (token_matches(parser, name, "ચેતાતંત્ર_તાલીમ_પગલું")) return 1;

    /* Pillar 2: Antariksh (અંતરીક્ષ) Satellite Telemetry & Orbital Mechanics */
    if (token_matches(parser, name, "orbit_sgp4_propagate")) return 1;
    if (token_matches(parser, name, "kaksha_sgp4_ganatri")) return 1;
    if (token_matches(parser, name, "કક્ષા_ગણતરી")) return 1;
    if (token_matches(parser, name, "ground_station_pass")) return 1;
    if (token_matches(parser, name, "station_sampark")) return 1;
    if (token_matches(parser, name, "સ્ટેશન_સંપર્ક")) return 1;
    if (token_matches(parser, name, "ccsds_packet_encode")) return 1;
    if (token_matches(parser, name, "ccsds_packet_kod")) return 1;
    if (token_matches(parser, name, "સીસીએસડીએસ_પેકેટ_કોડ")) return 1;
    if (token_matches(parser, name, "ccsds_packet_decode")) return 1;
    if (token_matches(parser, name, "ccsds_packet_khulaso")) return 1;
    if (token_matches(parser, name, "સીસીએસડીએસ_પેકેટ_ખુલાસો")) return 1;
    if (token_matches(parser, name, "doppler_shift_calc")) return 1;
    if (token_matches(parser, name, "doppler_ganatri")) return 1;
    if (token_matches(parser, name, "ડોપ્લર_ગણતરી")) return 1;
    if (token_matches(parser, name, "quaternion_slerp")) return 1;
    if (token_matches(parser, name, "quaternion_antarvesh")) return 1;
    if (token_matches(parser, name, "ચતુષ્કોણ_અંતર્વેશન")) return 1;

    /* Pillar 3: Samaya (સમય) Deterministic Hard Real-Time Scheduler & Timers */
    if (token_matches(parser, name, "sched_task_periodic")) return 1;
    if (token_matches(parser, name, "samay_kary_aavartak")) return 1;
    if (token_matches(parser, name, "સમય_કાર્ય_આવર્તક")) return 1;
    if (token_matches(parser, name, "sched_dispatch_edf")) return 1;
    if (token_matches(parser, name, "samay_chalak_edf")) return 1;
    if (token_matches(parser, name, "સમય_ચાલક_ઈડીએફ")) return 1;
    if (token_matches(parser, name, "sched_deadline_check")) return 1;
    if (token_matches(parser, name, "samay_maryada_tapas")) return 1;
    if (token_matches(parser, name, "સમય_મર્યાદા_તપાસ")) return 1;
    if (token_matches(parser, name, "timer_monotonic_micros")) return 1;
    if (token_matches(parser, name, "sukshma_samay")) return 1;
    if (token_matches(parser, name, "સૂક્ષ્મ_સમય")) return 1;
    if (token_matches(parser, name, "ringbuffer_bounded")) return 1;
    if (token_matches(parser, name, "chakriya_bafar")) return 1;
    if (token_matches(parser, name, "ચક્રીય_બફર")) return 1;
    if (token_matches(parser, name, "ringbuffer_push")) return 1;
    if (token_matches(parser, name, "chakriya_mukvo")) return 1;
    if (token_matches(parser, name, "ચક્રીય_મૂકવો")) return 1;

    /* Pillar 4: Pavitra (પવિત્ર) Additive Homomorphic Encryption & ZK Invariants */
    if (token_matches(parser, name, "paillier_keygen")) return 1;
    if (token_matches(parser, name, "paillier_jodi")) return 1;
    if (token_matches(parser, name, "પેલિયર_જોડી")) return 1;
    if (token_matches(parser, name, "paillier_encrypt")) return 1;
    if (token_matches(parser, name, "paillier_gupt")) return 1;
    if (token_matches(parser, name, "પેલિયર_ગુપ્ત")) return 1;
    if (token_matches(parser, name, "paillier_add_ciphertexts")) return 1;
    if (token_matches(parser, name, "paillier_sarvalo")) return 1;
    if (token_matches(parser, name, "પેલિયર_સરવાળો")) return 1;
    if (token_matches(parser, name, "paillier_decrypt")) return 1;
    if (token_matches(parser, name, "paillier_kholo")) return 1;
    if (token_matches(parser, name, "પેલિયર_ખોલો")) return 1;
    if (token_matches(parser, name, "zk_range_proof_generate")) return 1;
    if (token_matches(parser, name, "shunya_gnan_sabiti")) return 1;
    if (token_matches(parser, name, "શૂન્ય_જ્ઞાન_સાબિતી")) return 1;

    return 0;
}

static int is_builtin_v40(Parser *parser, Token name)
{
    /* === GujaratiLang v4.0.0: Grand Unification Milestone === */
    /* Pillar 1: Swayambhu (સ્વયંભૂ) Self-Hosting AST */
    if (token_matches(parser, name, "ast_parse")) return 1;
    if (token_matches(parser, name, "ast_vancho")) return 1;
    if (token_matches(parser, name, "એએસટી_વાંચો")) return 1;
    if (token_matches(parser, name, "ast_dump")) return 1;
    if (token_matches(parser, name, "ast_nikas")) return 1;
    if (token_matches(parser, name, "એએસટી_નિકાસ")) return 1;
    if (token_matches(parser, name, "ast_node_type")) return 1;
    if (token_matches(parser, name, "ast_nod_prakar")) return 1;
    if (token_matches(parser, name, "એએસટી_નોડ_પ્રકાર")) return 1;
    if (token_matches(parser, name, "ast_walk")) return 1;
    if (token_matches(parser, name, "ast_chalo")) return 1;
    if (token_matches(parser, name, "એએસટી_ચાલો")) return 1;
    if (token_matches(parser, name, "ast_transform")) return 1;
    if (token_matches(parser, name, "ast_badlo")) return 1;
    if (token_matches(parser, name, "એએસટી_બદલો")) return 1;
    if (token_matches(parser, name, "ast_eval")) return 1;
    if (token_matches(parser, name, "ast_mulyankan")) return 1;
    if (token_matches(parser, name, "એએસટી_મૂલ્યાંકન")) return 1;
    if (token_matches(parser, name, "ast_validate_syntax")) return 1;
    if (token_matches(parser, name, "ast_chakasani")) return 1;
    if (token_matches(parser, name, "એએસટી_ચકાસણી")) return 1;

    /* Pillar 2: Wasm (વાસ્મ) Pure C99 Binary Compiler */
    if (token_matches(parser, name, "wasm_module_create")) return 1;
    if (token_matches(parser, name, "wasm_module_bnavo")) return 1;
    if (token_matches(parser, name, "વાસ્મ_મોડ્યુલ_બનાવો")) return 1;
    if (token_matches(parser, name, "wasm_func_add")) return 1;
    if (token_matches(parser, name, "wasm_kary_umero")) return 1;
    if (token_matches(parser, name, "વાસ્મ_કાર્ય_ઉમેરો")) return 1;
    if (token_matches(parser, name, "wasm_memory_define")) return 1;
    if (token_matches(parser, name, "wasm_smruti_bnavo")) return 1;
    if (token_matches(parser, name, "વાસ્મ_સ્મૃતિ_બનાવો")) return 1;
    if (token_matches(parser, name, "wasm_export_symbol")) return 1;
    if (token_matches(parser, name, "wasm_nikas_chinha")) return 1;
    if (token_matches(parser, name, "વાસ્મ_નિકાસ_ચિહ્ન")) return 1;
    if (token_matches(parser, name, "wasm_emit_binary")) return 1;
    if (token_matches(parser, name, "wasm_binary_kramit")) return 1;
    if (token_matches(parser, name, "વાસ્મ_બાઈનરી_ક્રમિત")) return 1;
    if (token_matches(parser, name, "wasm_validate")) return 1;
    if (token_matches(parser, name, "wasm_chakasani")) return 1;
    if (token_matches(parser, name, "વાસ્મ_ચકાસણી")) return 1;
    if (token_matches(parser, name, "wasm_disassemble")) return 1;
    if (token_matches(parser, name, "wasm_vigathan")) return 1;
    if (token_matches(parser, name, "વાસ્મ_વિઘટન")) return 1;

    /* Pillar 3: Kavach Quantum (કવચ ક્વાન્ટમ) NIST Post-Quantum Cryptography */
    if (token_matches(parser, name, "pqc_mlkem_keypair")) return 1;
    if (token_matches(parser, name, "pqc_mlkem_jodi")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_એમએલકેઈએમ_જોડી")) return 1;
    if (token_matches(parser, name, "pqc_mlkem_encap")) return 1;
    if (token_matches(parser, name, "pqc_mlkem_bandho")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_એમએલકેઈએમ_બાંધો")) return 1;
    if (token_matches(parser, name, "pqc_mlkem_decap")) return 1;
    if (token_matches(parser, name, "pqc_mlkem_kholo")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_એમએલકેઈએમ_ખોલો")) return 1;
    if (token_matches(parser, name, "pqc_mldsa_keypair")) return 1;
    if (token_matches(parser, name, "pqc_mldsa_jodi")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_એમએલડીએસએ_જોડી")) return 1;
    if (token_matches(parser, name, "pqc_mldsa_sign")) return 1;
    if (token_matches(parser, name, "pqc_mldsa_sahi")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_એમએલડીએસએ_સહી")) return 1;
    if (token_matches(parser, name, "pqc_mldsa_verify")) return 1;
    if (token_matches(parser, name, "pqc_mldsa_chakasani")) return 1;
    if (token_matches(parser, name, "પીક્યુસી_એમએલડીએસએ_ચકાસણી")) return 1;

    /* Pillar 4: Sangh (સંઘ) Autonomous Agent Swarm & BFT Coordination */
    if (token_matches(parser, name, "swarm_init")) return 1;
    if (token_matches(parser, name, "sangh_saruaat")) return 1;
    if (token_matches(parser, name, "સંઘ_શરૂઆત")) return 1;
    if (token_matches(parser, name, "swarm_peer_register")) return 1;
    if (token_matches(parser, name, "sangh_sathi_umero")) return 1;
    if (token_matches(parser, name, "સંઘ_સાથી_ઉમેરો")) return 1;
    if (token_matches(parser, name, "swarm_proposal_submit")) return 1;
    if (token_matches(parser, name, "sangh_prastav_aapo")) return 1;
    if (token_matches(parser, name, "સંઘ_પ્રસ્તાવ_આપો")) return 1;
    if (token_matches(parser, name, "swarm_vote_cast")) return 1;
    if (token_matches(parser, name, "sangh_mat_aapo")) return 1;
    if (token_matches(parser, name, "સંઘ_મત_આપો")) return 1;
    if (token_matches(parser, name, "swarm_consensus_check")) return 1;
    if (token_matches(parser, name, "sangh_sammat_chakasani")) return 1;
    if (token_matches(parser, name, "સંઘ_સંમત_ચકાસણી")) return 1;
    if (token_matches(parser, name, "swarm_task_auction")) return 1;
    if (token_matches(parser, name, "sangh_kam_haraji")) return 1;
    if (token_matches(parser, name, "સંઘ_કામ_હરાજી")) return 1;

    return 0;
}

int is_builtin_function_name(Parser *parser, Token name)
{
    if (is_builtin_v60(parser, name)) return 1;
    if (is_builtin_v59(parser, name)) return 1;
    if (is_builtin_v58(parser, name)) return 1;
    if (is_builtin_v57(parser, name)) return 1;
    if (is_builtin_v56(parser, name)) return 1;
    if (is_builtin_v55(parser, name)) return 1;
    if (is_builtin_v54(parser, name)) return 1;
    if (is_builtin_v53(parser, name)) return 1;
    if (is_builtin_v52(parser, name)) return 1;
    if (is_builtin_v51(parser, name)) return 1;
    if (is_builtin_v50(parser, name)) return 1;
    if (is_builtin_v49(parser, name)) return 1;
    if (is_builtin_v48(parser, name)) return 1;
    if (is_builtin_v47(parser, name)) return 1;
    if (is_builtin_v46(parser, name)) return 1;
    if (is_builtin_v45(parser, name)) return 1;
    if (is_builtin_v44(parser, name)) return 1;
    if (is_builtin_v43(parser, name)) return 1;
    if (is_builtin_v42(parser, name)) return 1;
    if (is_builtin_v41(parser, name)) return 1;
    if (is_builtin_v40(parser, name)) return 1;
    if (is_builtin_v39(parser, name)) return 1;
    if (is_builtin_v3(parser, name)) return 1;
    if (is_builtin_v2(parser, name)) return 1;
    if (is_builtin_v1(parser, name)) return 1;
    return 0;
}

int store_input_string(Parser *parser, Token name, char *input)
{
    StringStorage *storage = parser->string_storage;
    if (storage->count == storage->capacity) {
        size_t capacity = storage->capacity == 0 ? 4 : storage->capacity * 2;
        char **items;
        if (capacity < storage->capacity ||
            capacity > (size_t)-1 / sizeof(*storage->items)) {
            free(input);
            report_error(parser, name.line, name.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
            return 0;
        }
        items = (char **)realloc(storage->items, capacity * sizeof(*items));
        if (items == NULL) {
            free(input);
            report_error(parser, name.line, name.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
            return 0;
        }
        storage->items = items;
        storage->capacity = capacity;
    }
    storage->items[storage->count++] = input;
    return 1;
}

int store_owned_string(Parser *parser, Token operation, char *string)
{
    StringStorage *storage = parser->string_storage;
    if (storage->count == storage->capacity) {
        size_t capacity = storage->capacity == 0 ? 4 : storage->capacity * 2;
        char **items;
        if (capacity < storage->capacity ||
            capacity > (size_t)-1 / sizeof(*storage->items)) {
            free(string);
            report_error(parser, operation.line, operation.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_STRING);
            return 0;
        }
        items = (char **)realloc(storage->items, capacity * sizeof(*items));
        if (items == NULL) {
            free(string);
            report_error(parser, operation.line, operation.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_STRING);
            return 0;
        }
        storage->items = items;
        storage->capacity = capacity;
    }
    storage->items[storage->count++] = string;
    return 1;
}

size_t decoded_string_length(Parser *parser, Value value)
{
    size_t index;
    size_t length = 0;
    const char *source = value.string_source == NULL ?
                         parser->source : value.string_source;
    if (value.owned_string != NULL) {
        return value.string_length;
    }
    for (index = 0; index < value.string_length; index++) {
        if (source[value.string_offset + index] == '\\') {
            index++;
        }
        length++;
    }
    return length;
}

size_t copy_value_string(Parser *parser, Value value, char *output)
{
    size_t index;
    size_t length = 0;
    const char *source = value.string_source == NULL ?
                         parser->source : value.string_source;
    if (value.owned_string != NULL) {
        memcpy(output, value.owned_string, value.string_length);
        return value.string_length;
    }
    for (index = 0; index < value.string_length; index++) {
        char character = source[value.string_offset + index];
        if (character == '\\' && index + 1 < value.string_length) {
            index++;
            switch (source[value.string_offset + index]) {
            case '"': character = '"'; break;
            case '\\': character = '\\'; break;
            case 'n': character = '\n'; break;
            case 'r': character = '\r'; break;
            case 't': character = '\t'; break;
            default: break;
            }
        }
        output[length++] = character;
    }
    return length;
}

char *value_to_c_string(Parser *parser, Value value)
{
    size_t len = decoded_string_length(parser, value);
    char *buf = (char *)malloc(len + 1);
    if (buf == NULL) {
        return NULL;
    }
    copy_value_string(parser, value, buf);
    buf[len] = '\0';
    return buf;
}

Dict *create_dict(Parser *parser, Token token)
{
    StringStorage *storage = parser->string_storage;
    Dict *dict;

    if (storage->dict_count == storage->dict_capacity) {
        size_t capacity = storage->dict_capacity == 0 ? 4 :
                          storage->dict_capacity * 2;
        Dict **dicts;
        if (capacity < storage->dict_capacity ||
            capacity > (size_t)-1 / sizeof(*storage->dicts)) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY);
            return NULL;
        }
        dicts = (Dict **)realloc(storage->dicts,
                                 capacity * sizeof(*dicts));
        if (dicts == NULL) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY);
            return NULL;
        }
        storage->dicts = dicts;
        storage->dict_capacity = capacity;
    }
    dict = (Dict *)calloc(1, sizeof(*dict));
    if (dict == NULL) {
        report_error(parser, token.line, token.column,
                     MESSAGE_OUT_OF_MEMORY);
        return NULL;
    }
    storage->dicts[storage->dict_count++] = dict;
    return dict;
}

Value *dict_get(Dict *dict, const char *key, size_t key_len)
{
    if (dict == NULL) return NULL;
    for (size_t i = 0; i < dict->count; i++) {
        if (dict->entries[i].key_length == key_len &&
            memcmp(dict->entries[i].key, key, key_len) == 0) {
            return &dict->entries[i].value;
        }
    }
    return NULL;
}

int dict_set(Parser *parser, Dict *dict, const char *key, size_t key_len,
                    Value val, Token token)
{
    if (dict == NULL) return 0;
    Value *existing = dict_get(dict, key, key_len);
    if (existing != NULL) {
        *existing = val;
        return 1;
    }
    if (dict->count == dict->capacity) {
        size_t new_cap = dict->capacity == 0 ? 4 : dict->capacity * 2;
        DictEntry *new_entries = (DictEntry *)realloc(dict->entries,
                                                      new_cap * sizeof(DictEntry));
        if (new_entries == NULL) {
            report_error(parser, token.line, token.column, MESSAGE_OUT_OF_MEMORY);
            return 0;
        }
        dict->entries = new_entries;
        dict->capacity = new_cap;
    }
    char *k_copy = (char *)malloc(key_len + 1);
    if (k_copy == NULL) {
        report_error(parser, token.line, token.column, MESSAGE_OUT_OF_MEMORY);
        return 0;
    }
    memcpy(k_copy, key, key_len);
    k_copy[key_len] = '\0';
    dict->entries[dict->count].key = k_copy;
    dict->entries[dict->count].key_length = key_len;
    dict->entries[dict->count].value = val;
    dict->count++;
    return 1;
}

int dict_delete(Dict *dict, const char *key, size_t key_len)
{
    if (dict == NULL) return 0;
    for (size_t i = 0; i < dict->count; i++) {
        if (dict->entries[i].key_length == key_len &&
            memcmp(dict->entries[i].key, key, key_len) == 0) {
            free(dict->entries[i].key);
            for (size_t j = i; j + 1 < dict->count; j++) {
                dict->entries[j] = dict->entries[j + 1];
            }
            dict->count--;
            return 1;
        }
    }
    return 0;
}

static int next_string_byte(Parser *parser, Value value, size_t *index)
{
    int character;
    const char *source = value.string_source == NULL ?
                         parser->source : value.string_source;
    if (value.owned_string != NULL) {
        return (unsigned char)value.owned_string[(*index)++];
    }
    character = (unsigned char)source[value.string_offset + *index];
    (*index)++;
    if (character == '\\' && *index < value.string_length) {
        switch (source[value.string_offset + *index]) {
        case '"': character = '"'; break;
        case '\\': character = '\\'; break;
        case 'n': character = '\n'; break;
        case 'r': character = '\r'; break;
        case 't': character = '\t'; break;
        default: break;
        }
        (*index)++;
    }
    return character;
}

int string_values_equal(Parser *parser, Value left, Value right)
{
    size_t left_index = 0;
    size_t right_index = 0;
    size_t left_length = decoded_string_length(parser, left);
    size_t right_length = decoded_string_length(parser, right);

    if (left_length != right_length) {
        return 0;
    }
    while (left_index < left_length) {
        if (next_string_byte(parser, left, &left_index) !=
            next_string_byte(parser, right, &right_index)) {
            return 0;
        }
    }
    return 1;
}

size_t string_codepoint_length(Parser *parser, Value value)
{
    size_t index = 0;
    size_t count = 0;
    while (index < value.string_length) {
        int character = next_string_byte(parser, value, &index);
        if (((unsigned char)character & 0xC0) != 0x80) {
            count++;
        }
    }
    return count;
}

size_t utf8_total_codepoints(const char *str, size_t str_len)
{
    size_t count = 0;
    size_t i;
    for (i = 0; i < str_len; i++) {
        if (((unsigned char)str[i] & 0xC0) != 0x80) {
            count++;
        }
    }
    return count;
}

unsigned int utf8_decode_codepoint(const char *bytes, size_t len)
{
    if (len == 0) return 0;
    unsigned char b0 = (unsigned char)bytes[0];
    if (b0 < 0x80) {
        return b0;
    } else if ((b0 & 0xE0) == 0xC0 && len >= 2) {
        return ((b0 & 0x1F) << 6) | ((unsigned char)bytes[1] & 0x3F);
    } else if ((b0 & 0xF0) == 0xE0 && len >= 3) {
        return ((b0 & 0x0F) << 12) | (((unsigned char)bytes[1] & 0x3F) << 6) | ((unsigned char)bytes[2] & 0x3F);
    } else if ((b0 & 0xF8) == 0xF0 && len >= 4) {
        return ((b0 & 0x07) << 18) | (((unsigned char)bytes[1] & 0x3F) << 12) | (((unsigned char)bytes[2] & 0x3F) << 6) | ((unsigned char)bytes[3] & 0x3F);
    }
    return b0;
}

size_t utf8_encode_codepoint(unsigned int cp, char *out_bytes)
{
    if (cp <= 0x7F) {
        out_bytes[0] = (char)cp;
        return 1;
    } else if (cp <= 0x7FF) {
        out_bytes[0] = (char)(0xC0 | ((cp >> 6) & 0x1F));
        out_bytes[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    } else if (cp <= 0xFFFF) {
        out_bytes[0] = (char)(0xE0 | ((cp >> 12) & 0x0F));
        out_bytes[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out_bytes[2] = (char)(0x80 | (cp & 0x3F));
        return 3;
    } else {
        out_bytes[0] = (char)(0xF0 | ((cp >> 18) & 0x07));
        out_bytes[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
        out_bytes[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out_bytes[3] = (char)(0x80 | (cp & 0x3F));
        return 4;
    }
}
size_t utf8_codepoint_to_byte_offset(const char *str, size_t str_len, size_t target_cp)
{
    size_t cp = 0;
    size_t i = 0;
    while (i < str_len && cp < target_cp) {
        i++;
        while (i < str_len && ((unsigned char)str[i] & 0xC0) == 0x80) {
            i++;
        }
        cp++;
    }
    return i;
}

int concatenate_strings(Parser *parser, Token operation,
                               Value left, Value right, Value *result)
{
    size_t left_length = decoded_string_length(parser, left);
    size_t right_length = decoded_string_length(parser, right);
    size_t total_length;
    char *string;

    if (left_length == (size_t)-1 ||
        right_length > (size_t)-1 - left_length - 1) {
        report_error(parser, operation.line, operation.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_STRING);
        return 0;
    }
    total_length = left_length + right_length;
    string = (char *)malloc(total_length + 1);
    if (string == NULL) {
        report_error(parser, operation.line, operation.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_STRING);
        return 0;
    }
    left_length = copy_value_string(parser, left, string);
    right_length = copy_value_string(parser, right, string + left_length);
    string[left_length + right_length] = '\0';
    if (!store_owned_string(parser, operation, string)) {
        return 0;
    }

    *result = number_value(0.0);
    result->kind = VALUE_STRING;
    result->string_length = left_length + right_length;
    result->owned_string = string;
    return 1;
}

int read_input_line(Parser *parser, Token name, Value prompt,
                           Value *result)
{
    size_t capacity = 64;
    size_t length = 0;
    int received_character = 0;
    char *input = (char *)malloc(capacity);
    int character;

    if (input == NULL) {
        report_error(parser, name.line, name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
        return 0;
    }
    if (prompt.owned_string != NULL) {
        if (fwrite(prompt.owned_string, 1, prompt.string_length, stdout) !=
                prompt.string_length ||
            fflush(stdout) == EOF) {
            free(input);
            report_error(parser, name.line, name.column, MESSAGE_WRITE_OUTPUT);
            return 0;
        }
    } else if (!write_string(parser, stdout,
                             prompt.string_source == NULL ?
                                 parser->source : prompt.string_source,
                             prompt.string_offset,
                             prompt.string_length) ||
               fflush(stdout) == EOF) {
        free(input);
        report_error(parser, name.line, name.column, MESSAGE_WRITE_OUTPUT);
        return 0;
    }

    while ((character = fgetc(stdin)) != EOF && character != '\n') {
        received_character = 1;
        if (character == '\0') {
            free(input);
            report_error(parser, name.line, name.column,
                         MESSAGE_COULD_NOT_READ_INPUT);
            return 0;
        }
        if (length + 1 >= capacity) {
            size_t new_capacity;
            char *new_input;
            if (capacity > (size_t)-1 / 2) {
                free(input);
                report_error(parser, name.line, name.column,
                             MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
                return 0;
            }
            new_capacity = capacity * 2;
            new_input = (char *)realloc(input, new_capacity);
            if (new_input == NULL) {
                free(input);
                report_error(parser, name.line, name.column,
                             MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
                return 0;
            }
            input = new_input;
            capacity = new_capacity;
        }
        input[length++] = (char)character;
    }
    if (ferror(stdin) || (character == EOF && !received_character)) {
        free(input);
        report_error(parser, name.line, name.column,
                     MESSAGE_COULD_NOT_READ_INPUT);
        return 0;
    }
    if (length > 0 && input[length - 1] == '\r') {
        length--;
    }
    input[length] = '\0';
    if (!store_input_string(parser, name, input)) {
        return 0;
    }

    *result = number_value(0.0);
    result->kind = VALUE_STRING;
    result->string_length = length;
    result->owned_string = input;
    return 1;
}

void sb_init(StringBuffer *sb)
{
    sb->capacity = 64;
    sb->length = 0;
    sb->failed = 0;
    sb->data = (char *)malloc(sb->capacity);
    if (sb->data == NULL) {
        sb->failed = 1;
    } else {
        sb->data[0] = '\0';
    }
}

void sb_append(StringBuffer *sb, const char *str, size_t len)
{
    if (sb->failed || len == 0) {
        return;
    }
    if (sb->length + len + 1 > sb->capacity) {
        size_t new_cap = sb->capacity * 2;
        char *new_data;
        if (new_cap < sb->length + len + 1) {
            new_cap = sb->length + len + 16;
        }
        new_data = (char *)realloc(sb->data, new_cap);
        if (new_data == NULL) {
            sb->failed = 1;
            return;
        }
        sb->data = new_data;
        sb->capacity = new_cap;
    }
    memcpy(sb->data + sb->length, str, len);
    sb->length += len;
    sb->data[sb->length] = '\0';
}

static void sb_free(StringBuffer *sb)
{
    if (sb != NULL && sb->data != NULL) {
        free(sb->data);
        sb->data = NULL;
    }
    if (sb != NULL) {
        sb->length = 0;
        sb->capacity = 0;
    }
}

void format_value_to_buffer(Parser *parser, Value value,
                                   StringBuffer *sb, List **ancestors,
                                   size_t depth)
{
    size_t index;
    if (sb->failed) {
        return;
    }
    if (value.kind == VALUE_STRING) {
        if (value.owned_string != NULL) {
            sb_append(sb, value.owned_string, value.string_length);
        } else {
            size_t len = decoded_string_length(parser, value);
            char *temp = (char *)malloc(len + 1);
            if (temp == NULL) {
                sb->failed = 1;
                return;
            }
            copy_value_string(parser, value, temp);
            sb_append(sb, temp, len);
            free(temp);
        }
        return;
    }
    if (value.kind == VALUE_LIST) {
        if (depth >= 256) {
            sb_append(sb, "[...]", 5);
            return;
        }
        for (index = 0; index < depth; index++) {
            if (ancestors[index] == value.list) {
                sb_append(sb, "<cycle>", 7);
                return;
            }
        }
        ancestors[depth] = value.list;
        sb_append(sb, "[", 1);
        for (index = 0; index < value.list->count; index++) {
            if (index > 0) {
                sb_append(sb, ", ", 2);
            }
            format_value_to_buffer(parser, value.list->items[index], sb,
                                   ancestors, depth + 1);
        }
        sb_append(sb, "]", 1);
        return;
    }
    if (value.kind == VALUE_DICT) {
        if (depth >= 256) {
            sb_append(sb, "{...}", 5);
            return;
        }
        sb_append(sb, "{", 1);
        for (index = 0; index < value.dict->count; index++) {
            if (index > 0) {
                sb_append(sb, ", ", 2);
            }
            sb_append(sb, value.dict->entries[index].key,
                      value.dict->entries[index].key_length);
            sb_append(sb, ": ", 2);
            format_value_to_buffer(parser, value.dict->entries[index].value,
                                   sb, ancestors, depth + 1);
        }
        sb_append(sb, "}", 1);
        return;
    }
    if (value.kind == VALUE_NULL) {
        sb_append(sb, "\xE0\xAA\xA8\xE0\xAA\x95\xE0\xAA\xBE\xE0\xAA\xAE\xE0\xAB\x8B", 15);
        return;
    }
    {
        char num_buf[64];
        snprintf(num_buf, sizeof(num_buf), "%.15g", value.number);
        sb_append(sb, num_buf, strlen(num_buf));
    }
}

int format_value_as_string(Parser *parser, Token name, Value value,
                                  Value *result)
{
    List *ancestors[256];
    StringBuffer sb;
    sb_init(&sb);
    if (sb.failed) {
        report_error(parser, name.line, name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_STRING);
        return 0;
    }
    format_value_to_buffer(parser, value, &sb, ancestors, 0);
    if (sb.failed) {
        free(sb.data);
        report_error(parser, name.line, name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_STRING);
        return 0;
    }
    if (!store_owned_string(parser, name, sb.data)) {
        return 0;
    }
    *result = number_value(0.0);
    result->kind = VALUE_STRING;
    result->string_length = sb.length;
    result->owned_string = sb.data;
    return 1;
}

int values_are_equal(Parser *parser, Value a, Value b)
{
    if (a.kind != b.kind) {
        return 0;
    }
    if (a.kind == VALUE_NUMBER) {
        return a.number == b.number;
    }
    if (a.kind == VALUE_STRING) {
        return string_values_equal(parser, a, b);
    }
    if (a.kind == VALUE_NULL) {
        return 1;
    }
    if (a.kind == VALUE_LIST) {
        return a.list == b.list;
    }
    if (a.kind == VALUE_DICT) {
        return a.dict == b.dict;
    }
    return 0;
}

int compare_sort_values(Parser *parser, Value a, Value b)
{
    if (a.kind != b.kind) {
        return a.kind < b.kind ? -1 : 1;
    }
    if (a.kind == VALUE_NUMBER) {
        if (a.number < b.number) return -1;
        if (a.number > b.number) return 1;
        return 0;
    }
    if (a.kind == VALUE_STRING) {
        size_t a_len = decoded_string_length(parser, a);
        size_t b_len = decoded_string_length(parser, b);
        size_t min_len = a_len < b_len ? a_len : b_len;
        size_t a_idx = 0;
        size_t b_idx = 0;
        size_t i;
        for (i = 0; i < min_len; i++) {
            unsigned char cb_a = (unsigned char)next_string_byte(parser, a, &a_idx);
            unsigned char cb_b = (unsigned char)next_string_byte(parser, b, &b_idx);
            if (cb_a < cb_b) return -1;
            if (cb_a > cb_b) return 1;
        }
        if (a_len < b_len) return -1;
        if (a_len > b_len) return 1;
        return 0;
    }
    return 0;
}

Value pad_string_value(Parser *parser, Token name, Value str_val,
                              Value width_val, Value *opt_pad_val, int is_left)
{
    Value result = str_val;
    size_t target_width = (size_t)width_val.number;
    size_t str_cp = string_codepoint_length(parser, str_val);
    size_t pad_cp;
    size_t needed_cp;
    size_t str_bytes;
    size_t pad_bytes;
    size_t full_repeats;
    size_t rem_cp;
    size_t rem_bytes;
    size_t pad_total_bytes;
    size_t total_bytes;
    char *str_buf;
    char *pad_buf;
    char *out_buf;
    size_t r;

    if (str_cp >= target_width) {
        return str_val;
    }

    if (opt_pad_val != NULL) {
        pad_cp = string_codepoint_length(parser, *opt_pad_val);
        if (pad_cp == 0) {
            return str_val;
        }
        pad_bytes = decoded_string_length(parser, *opt_pad_val);
        pad_buf = (char *)malloc(pad_bytes + 1);
        if (pad_buf == NULL) {
            report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
            return result;
        }
        copy_value_string(parser, *opt_pad_val, pad_buf);
        pad_buf[pad_bytes] = '\0';
    } else {
        pad_cp = 1;
        pad_bytes = 1;
        pad_buf = (char *)malloc(2);
        if (pad_buf == NULL) {
            report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
            return result;
        }
        pad_buf[0] = ' ';
        pad_buf[1] = '\0';
    }

    needed_cp = target_width - str_cp;
    str_bytes = decoded_string_length(parser, str_val);
    str_buf = (char *)malloc(str_bytes + 1);
    if (str_buf == NULL) {
        free(pad_buf);
        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
        return result;
    }
    copy_value_string(parser, str_val, str_buf);
    str_buf[str_bytes] = '\0';

    full_repeats = needed_cp / pad_cp;
    rem_cp = needed_cp % pad_cp;
    rem_bytes = utf8_codepoint_to_byte_offset(pad_buf, pad_bytes, rem_cp);

    if (full_repeats > 0 && pad_bytes > (size_t)-1 / full_repeats) {
        free(str_buf);
        free(pad_buf);
        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
        return result;
    }
    pad_total_bytes = full_repeats * pad_bytes + rem_bytes;
    if (str_bytes > (size_t)-1 - pad_total_bytes) {
        free(str_buf);
        free(pad_buf);
        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
        return result;
    }
    total_bytes = str_bytes + pad_total_bytes;

    out_buf = (char *)malloc(total_bytes + 1);
    if (out_buf == NULL) {
        free(str_buf);
        free(pad_buf);
        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
        return result;
    }

    if (is_left) {
        char *ptr = out_buf;
        for (r = 0; r < full_repeats; r++) {
            memcpy(ptr, pad_buf, pad_bytes);
            ptr += pad_bytes;
        }
        if (rem_bytes > 0) {
            memcpy(ptr, pad_buf, rem_bytes);
            ptr += rem_bytes;
        }
        memcpy(ptr, str_buf, str_bytes);
    } else {
        char *ptr = out_buf;
        memcpy(ptr, str_buf, str_bytes);
        ptr += str_bytes;
        for (r = 0; r < full_repeats; r++) {
            memcpy(ptr, pad_buf, pad_bytes);
            ptr += pad_bytes;
        }
        if (rem_bytes > 0) {
            memcpy(ptr, pad_buf, rem_bytes);
            ptr += rem_bytes;
        }
    }
    out_buf[total_bytes] = '\0';
    free(str_buf);
    free(pad_buf);

    if (store_owned_string(parser, name, out_buf)) {
        result = number_value(0.0);
        result.kind = VALUE_STRING;
        result.string_length = total_bytes;
        result.owned_string = out_buf;
    }
    return result;
}

int g_script_argc = 0;
char **g_script_argv = NULL;

Value make_owned_string_value(Parser *parser, Token name, char *data, size_t length)
{
    Value result = number_value(0.0);
    if (!store_owned_string(parser, name, data)) {
        return null_value();
    }
    result.kind = VALUE_STRING;
    result.string_length = length;
    result.owned_string = data;
    return result;
}

static const uint32_t sha256_k[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

static void sha256_transform(SHA256Context *ctx, const uint8_t data[])
{
    uint32_t a, b, c, d, e, f, g, h, i, j, t1, t2, m[64];
    for (i = 0, j = 0; i < 16; ++i, j += 4)
        m[i] = ((uint32_t)data[j] << 24) | ((uint32_t)data[j + 1] << 16) | ((uint32_t)data[j + 2] << 8) | ((uint32_t)data[j + 3]);
    for (; i < 64; ++i)
        m[i] = SHA256_SIG1(m[i - 2]) + m[i - 7] + SHA256_SIG0(m[i - 15]) + m[i - 16];
    a = ctx->state[0]; b = ctx->state[1]; c = ctx->state[2]; d = ctx->state[3];
    e = ctx->state[4]; f = ctx->state[5]; g = ctx->state[6]; h = ctx->state[7];
    for (i = 0; i < 64; ++i) {
        t1 = h + SHA256_EP1(e) + SHA256_CH(e, f, g) + sha256_k[i] + m[i];
        t2 = SHA256_EP0(a) + SHA256_MAJ(a, b, c);
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    ctx->state[0] += a; ctx->state[1] += b; ctx->state[2] += c; ctx->state[3] += d;
    ctx->state[4] += e; ctx->state[5] += f; ctx->state[6] += g; ctx->state[7] += h;
}

void sha256_init(SHA256Context *ctx)
{
    ctx->datalen = 0;
    ctx->bitlen = 0;
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
}

void sha256_update(SHA256Context *ctx, const uint8_t data[], size_t len)
{
    size_t i;
    for (i = 0; i < len; ++i) {
        ctx->data[ctx->datalen] = data[i];
        ctx->datalen++;
        if (ctx->datalen == 64) {
            sha256_transform(ctx, ctx->data);
            ctx->bitlen += 512;
            ctx->datalen = 0;
        }
    }
}

void sha256_final(SHA256Context *ctx, uint8_t hash[])
{
    uint32_t i = ctx->datalen;
    if (ctx->datalen < 56) {
        ctx->data[i++] = 0x80;
        while (i < 56) ctx->data[i++] = 0x00;
    } else {
        ctx->data[i++] = 0x80;
        while (i < 64) ctx->data[i++] = 0x00;
        sha256_transform(ctx, ctx->data);
        memset(ctx->data, 0, 56);
    }
    ctx->bitlen += (unsigned long long)ctx->datalen * 8;
    ctx->data[63] = (uint8_t)(ctx->bitlen);
    ctx->data[62] = (uint8_t)(ctx->bitlen >> 8);
    ctx->data[61] = (uint8_t)(ctx->bitlen >> 16);
    ctx->data[60] = (uint8_t)(ctx->bitlen >> 24);
    ctx->data[59] = (uint8_t)(ctx->bitlen >> 32);
    ctx->data[58] = (uint8_t)(ctx->bitlen >> 40);
    ctx->data[57] = (uint8_t)(ctx->bitlen >> 48);
    ctx->data[56] = (uint8_t)(ctx->bitlen >> 56);
    sha256_transform(ctx, ctx->data);
    for (i = 0; i < 4; ++i) {
        hash[i]      = (uint8_t)((ctx->state[0] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 4]  = (uint8_t)((ctx->state[1] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 8]  = (uint8_t)((ctx->state[2] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 12] = (uint8_t)((ctx->state[3] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 16] = (uint8_t)((ctx->state[4] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 20] = (uint8_t)((ctx->state[5] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 24] = (uint8_t)((ctx->state[6] >> (24 - i * 8)) & 0x000000ff);
        hash[i + 28] = (uint8_t)((ctx->state[7] >> (24 - i * 8)) & 0x000000ff);
    }
}

char *sha256_hash_string(const char *input, size_t len)
{
    SHA256Context ctx;
    uint8_t hash[32];
    static const char hex_chars[] = "0123456789abcdef";
    char *output_hex = (char *)malloc(65);
    size_t i;
    if (!output_hex) return NULL;
    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t *)input, len);
    sha256_final(&ctx, hash);
    for (i = 0; i < 32; ++i) {
        output_hex[i * 2]     = hex_chars[(hash[i] >> 4) & 0x0f];
        output_hex[i * 2 + 1] = hex_chars[hash[i] & 0x0f];
    }
    output_hex[64] = '\0';
    return output_hex;
}

/* --- Base64 Implementation --- */
static const char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

char *base64_encode_str(const unsigned char *data, size_t input_length, size_t *output_length)
{
    size_t out_len = 4 * ((input_length + 2) / 3);
    char *encoded_data = (char *)malloc(out_len + 1);
    size_t i, j;
    if (encoded_data == NULL) return NULL;
    for (i = 0, j = 0; i < input_length;) {
        int has_b = (i + 1 < input_length);
        int has_c = (i + 2 < input_length);
        uint32_t octet_a = (unsigned char)data[i++];
        uint32_t octet_b = has_b ? (unsigned char)data[i++] : 0;
        uint32_t octet_c = has_c ? (unsigned char)data[i++] : 0;
        uint32_t triple = (octet_a << 16) + (octet_b << 8) + octet_c;
        encoded_data[j++] = b64_table[(triple >> 18) & 0x3F];
        encoded_data[j++] = b64_table[(triple >> 12) & 0x3F];
        encoded_data[j++] = has_b ? b64_table[(triple >> 6) & 0x3F] : '=';
        encoded_data[j++] = has_c ? b64_table[triple & 0x3F] : '=';
    }
    encoded_data[out_len] = '\0';
    if (output_length) *output_length = out_len;
    return encoded_data;
}

static int b64_char_val(char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

char *base64_decode_str(const char *data, size_t input_length, size_t *output_length)
{
    size_t i, j = 0;
    size_t pad = 0;
    size_t valid_len = 0;
    for (i = 0; i < input_length; i++) {
        if (data[i] == '=') pad++;
        else if (b64_char_val(data[i]) >= 0) valid_len++;
    }
    size_t total_chars = valid_len + pad;
    if (total_chars == 0 || (total_chars % 4) != 0) return NULL;
    size_t out_len = (total_chars / 4) * 3 - pad;
    char *decoded_data = (char *)malloc(out_len + 1);
    if (!decoded_data) return NULL;
    for (i = 0; i < input_length;) {
        int v[4] = {-1, -1, -1, -1};
        int count = 0;
        while (i < input_length && count < 4) {
            char c = data[i++];
            if (c == '=') { v[count++] = 0; }
            else {
                int val = b64_char_val(c);
                if (val >= 0) v[count++] = val;
            }
        }
        if (count == 4) {
            uint32_t triple = (v[0] << 18) + (v[1] << 12) + (v[2] << 6) + v[3];
            if (j < out_len) decoded_data[j++] = (char)((triple >> 16) & 0xFF);
            if (j < out_len) decoded_data[j++] = (char)((triple >> 8) & 0xFF);
            if (j < out_len) decoded_data[j++] = (char)(triple & 0xFF);
        }
    }
    decoded_data[out_len] = '\0';
    if (output_length) *output_length = out_len;
    return decoded_data;
}

/* --- Levenshtein Distance --- */
size_t calc_levenshtein(const char *s1, size_t len1, const char *s2, size_t len2)
{
    size_t *d;
    size_t i, j;
    if (len1 == 0) return len2;
    if (len2 == 0) return len1;
    d = (size_t *)malloc((len2 + 1) * sizeof(size_t));
    if (!d) return 0;
    for (j = 0; j <= len2; j++) d[j] = j;
    for (i = 1; i <= len1; i++) {
        size_t prev = d[0];
        d[0] = i;
        for (j = 1; j <= len2; j++) {
            size_t temp = d[j];
            size_t cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            size_t min = d[j] + 1;
            if (d[j - 1] + 1 < min) min = d[j - 1] + 1;
            if (prev + cost < min) min = prev + cost;
            d[j] = min;
            prev = temp;
        }
    }
    size_t result = d[len2];
    free(d);
    return result;
}

/* --- Wildcard Pattern Matcher --- */
int wildcard_match(const char *pat, const char *str)
{
    while (*pat) {
        if (*pat == '*') {
            while (*(pat + 1) == '*') pat++;
            if (*(pat + 1) == '\0') return 1;
            while (*str) {
                if (wildcard_match(pat + 1, str)) return 1;
                str++;
            }
            return wildcard_match(pat + 1, str);
        } else if (*pat == '?' || *pat == *str) {
            if (*str == '\0') return 0;
            pat++;
            str++;
        } else {
            return 0;
        }
    }
    return *str == '\0';
}

/* --- Global Substring Replacement --- */
char *string_replace_all(const char *src, const char *target, const char *replacement)
{
    size_t src_len = strlen(src);
    size_t tgt_len = strlen(target);
    size_t rep_len = strlen(replacement);
    StringBuffer sb;
    sb_init(&sb);
    if (tgt_len == 0) {
        sb_append(&sb, src, src_len);
        return sb.data;
    }
    const char *p = src;
    while (*p) {
        const char *found = strstr(p, target);
        if (!found) {
            sb_append(&sb, p, strlen(p));
            break;
        }
        sb_append(&sb, p, (size_t)(found - p));
        sb_append(&sb, replacement, rep_len);
        p = found + tgt_len;
    }
    return sb.data;
}

/* --- Title Case & Capitalize First --- */
char *string_to_title_case(const char *src, size_t len)
{
    char *out = (char *)malloc(len + 1);
    if (!out) return NULL;
    int capitalize_next = 1;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)src[i];
        if (c == ' ' || c == '\t' || c == '\n' || c == '_' || c == '-') {
            out[i] = (char)c;
            capitalize_next = 1;
        } else if (capitalize_next && c >= 'a' && c <= 'z') {
            out[i] = (char)(c - 'a' + 'A');
            capitalize_next = 0;
        } else if (!capitalize_next && c >= 'A' && c <= 'Z') {
            out[i] = (char)(c - 'A' + 'a');
        } else {
            out[i] = (char)c;
            capitalize_next = 0;
        }
    }
    out[len] = '\0';
    return out;
}

char *string_capitalize_first(const char *src, size_t len)
{
    char *out = (char *)malloc(len + 1);
    if (!out) return NULL;
    memcpy(out, src, len);
    out[len] = '\0';
    if (len > 0 && out[0] >= 'a' && out[0] <= 'z') {
        out[0] = (char)(out[0] - 'a' + 'A');
    }
    return out;
}

/* --- Radix Conversions --- */
char *int_to_bin_string(long long num)
{
    char buf[66];
    int pos = 0;
    unsigned long long n;
    int is_neg = 0;
    if (num == 0) return copy_string("0");
    if (num < 0) { is_neg = 1; n = (unsigned long long)(-num); }
    else n = (unsigned long long)num;
    while (n > 0) {
        buf[pos++] = (n & 1) ? '1' : '0';
        n >>= 1;
    }
    if (is_neg) buf[pos++] = '-';
    buf[pos] = '\0';
    for (int l = 0, r = pos - 1; l < r; l++, r--) {
        char tmp = buf[l]; buf[l] = buf[r]; buf[r] = tmp;
    }
    return copy_string(buf);
}

char *int_to_hex_string(long long num)
{
    char buf[32];
    if (num < 0) {
        snprintf(buf, sizeof(buf), "-%llx", (unsigned long long)(-num));
    } else {
        snprintf(buf, sizeof(buf), "%llx", (unsigned long long)num);
    }
    return copy_string(buf);
}

/* --- Directory / Folder Helpers --- */
#ifdef _WIN32
int platform_folder_exists(const char *path)
{
    DWORD attrs = GetFileAttributesA(path);
    return (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) ? 1 : 0;
}

int platform_folder_create(const char *path)
{
    if (CreateDirectoryA(path, NULL)) return 1;
    return GetLastError() == ERROR_ALREADY_EXISTS ? 1 : 0;
}

List *platform_folder_list(Parser *parser, Token name, const char *path)
{
    char search_path[MAX_PATH];
    WIN32_FIND_DATAA fd;
    HANDLE hFind;
    List *list = create_list(parser, name);
    if (!list) return NULL;
    snprintf(search_path, sizeof(search_path), "%s\\*", path);
    hFind = FindFirstFileA(search_path, &fd);
    if (hFind == INVALID_HANDLE_VALUE) return list;
    do {
        if (strcmp(fd.cFileName, ".") != 0 && strcmp(fd.cFileName, "..") != 0) {
            char *fname = copy_string(fd.cFileName);
            if (fname) {
                Value val = make_owned_string_value(parser, name, fname, strlen(fname));
                append_list_item(parser, list, val, name);
            }
        }
    } while (FindNextFileA(hFind, &fd));
    FindClose(hFind);
    return list;
}
#else
int platform_folder_exists(const char *path)
{
    struct stat st;
    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) return 1;
    return 0;
}

int platform_folder_create(const char *path)
{
    if (mkdir(path, 0777) == 0) return 1;
    return errno == EEXIST ? 1 : 0;
}

List *platform_folder_list(Parser *parser, Token name, const char *path)
{
    DIR *dir;
    struct dirent *ent;
    List *list = create_list(parser, name);
    if (!list) return NULL;
    dir = opendir(path);
    if (!dir) return list;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") != 0 && strcmp(ent->d_name, "..") != 0) {
            char *fname = copy_string(ent->d_name);
            if (fname) {
                Value val = make_owned_string_value(parser, name, fname, strlen(fname));
                append_list_item(parser, list, val, name);
            }
        }
    }
    closedir(dir);
    return list;
}
#endif

/* --- Matrix Math --- */
Value matrix_add(Parser *parser, Token name, Value m1, Value m2)
{
    if (m1.kind != VALUE_LIST || m2.kind != VALUE_LIST) {
        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
        return null_value();
    }
    size_t rows = m1.list->count;
    if (rows != m2.list->count || rows == 0) {
        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
        return null_value();
    }
    List *res = create_list(parser, name);
    for (size_t r = 0; r < rows; r++) {
        Value row1 = m1.list->items[r];
        Value row2 = m2.list->items[r];
        if (row1.kind != VALUE_LIST || row2.kind != VALUE_LIST || row1.list->count != row2.list->count) {
            report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
            return null_value();
        }
        List *res_row = create_list(parser, name);
        for (size_t c = 0; c < row1.list->count; c++) {
            Value v1 = row1.list->items[c];
            Value v2 = row2.list->items[c];
            if (v1.kind != VALUE_NUMBER || v2.kind != VALUE_NUMBER) {
                report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
                return null_value();
            }
            append_list_item(parser, res_row, number_value(v1.number + v2.number), name);
        }
        Value rv = number_value(0.0);
        rv.kind = VALUE_LIST;
        rv.list = res_row;
        append_list_item(parser, res, rv, name);
    }
    Value v = number_value(0.0);
    v.kind = VALUE_LIST;
    v.list = res;
    return v;
}

Value matrix_multiply(Parser *parser, Token name, Value m1, Value m2)
{
    if (m1.kind != VALUE_LIST || m2.kind != VALUE_LIST) {
        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
        return null_value();
    }
    size_t r1 = m1.list->count;
    size_t r2 = m2.list->count;
    if (r1 == 0 || r2 == 0) {
        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
        return null_value();
    }
    if (m1.list->items[0].kind != VALUE_LIST || m2.list->items[0].kind != VALUE_LIST) {
        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
        return null_value();
    }
    size_t c1 = m1.list->items[0].list->count;
    size_t c2 = m2.list->items[0].list->count;
    if (c1 != r2 || c1 == 0 || c2 == 0) {
        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
        return null_value();
    }
    List *res = create_list(parser, name);
    for (size_t i = 0; i < r1; i++) {
        List *row = create_list(parser, name);
        for (size_t j = 0; j < c2; j++) {
            double sum = 0.0;
            for (size_t k = 0; k < c1; k++) {
                Value a = m1.list->items[i].list->items[k];
                Value b = m2.list->items[k].list->items[j];
                if (a.kind != VALUE_NUMBER || b.kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_MATRIX_LISTS);
                    return null_value();
                }
                sum += a.number * b.number;
            }
            append_list_item(parser, row, number_value(sum), name);
        }
        Value rv = number_value(0.0);
        rv.kind = VALUE_LIST;
        rv.list = row;
        append_list_item(parser, res, rv, name);
    }
    Value v = number_value(0.0);
    v.kind = VALUE_LIST;
    v.list = res;
    return v;
}

/* --- String Formatting Template --- */
char *format_template(Parser *parser, const char *fmt, size_t fmt_len, const Value *args, size_t arg_count, size_t *out_len)
{
    StringBuffer sb;
    sb_init(&sb);
    size_t auto_idx = 1;
    size_t i = 0;
    while (i < fmt_len) {
        if (fmt[i] == '{') {
            if (i + 1 < fmt_len && fmt[i + 1] == '{') {
                sb_append(&sb, "{", 1);
                i += 2;
                continue;
            }
            size_t close = i + 1;
            while (close < fmt_len && fmt[close] != '}') close++;
            if (close < fmt_len) {
                size_t target_idx = 0;
                if (close == i + 1) {
                    target_idx = auto_idx++;
                } else {
                    target_idx = (size_t)strtoul(fmt + i + 1, NULL, 10) + 1;
                }
                if (target_idx < arg_count) {
                    List *ancestors[256];
                    format_value_to_buffer(parser, args[target_idx], &sb, ancestors, 0);
                }
                i = close + 1;
                continue;
            }
        }
        sb_append(&sb, &fmt[i], 1);
        i++;
    }
    *out_len = sb.length;
    return sb.data;
}

/* --- JSON Formatting & Parsing --- */
void json_format_value(Parser *parser, Value value, StringBuffer *sb, List **ancestors, size_t depth)
{
    if (sb->failed) return;
    if (value.kind == VALUE_NULL) {
        sb_append(sb, "null", 4);
    } else if (value.kind == VALUE_NUMBER) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%.15g", value.number);
        sb_append(sb, buf, strlen(buf));
    } else if (value.kind == VALUE_STRING) {
        sb_append(sb, "\"", 1);
        char *str = value_to_c_string(parser, value);
        if (str) {
            for (size_t i = 0; str[i] != '\0'; i++) {
                unsigned char c = (unsigned char)str[i];
                if (c == '"') sb_append(sb, "\\\"", 2);
                else if (c == '\\') sb_append(sb, "\\\\", 2);
                else if (c == '\n') sb_append(sb, "\\n", 2);
                else if (c == '\r') sb_append(sb, "\\r", 2);
                else if (c == '\t') sb_append(sb, "\\t", 2);
                else sb_append(sb, (const char *)&c, 1);
            }
            free(str);
        }
        sb_append(sb, "\"", 1);
    } else if (value.kind == VALUE_LIST) {
        if (depth >= 128) { sb_append(sb, "[]", 2); return; }
        for (size_t i = 0; i < depth; i++) {
            if (ancestors[i] == value.list) { sb_append(sb, "[]", 2); return; }
        }
        ancestors[depth] = value.list;
        sb_append(sb, "[", 1);
        for (size_t i = 0; i < value.list->count; i++) {
            if (i > 0) sb_append(sb, ", ", 2);
            json_format_value(parser, value.list->items[i], sb, ancestors, depth + 1);
        }
        sb_append(sb, "]", 1);
    } else if (value.kind == VALUE_DICT) {
        if (depth >= 128) { sb_append(sb, "{}", 2); return; }
        sb_append(sb, "{", 1);
        for (size_t i = 0; i < value.dict->count; i++) {
            if (i > 0) sb_append(sb, ", ", 2);
            sb_append(sb, "\"", 1);
            sb_append(sb, value.dict->entries[i].key, value.dict->entries[i].key_length);
            sb_append(sb, "\": ", 3);
            json_format_value(parser, value.dict->entries[i].value, sb, ancestors, depth + 1);
        }
        sb_append(sb, "}", 1);
    }
}

void skip_json_whitespace(const char **p)
{
    while (**p == ' ' || **p == '\t' || **p == '\n' || **p == '\r') {
        (*p)++;
    }
}

Value parse_json_value(Parser *parser, Token token, const char **p, int *err)
{
    skip_json_whitespace(p);
    if (**p == '\0') {
        *err = 1;
        return null_value();
    }
    if (**p == 'n' && strncmp(*p, "null", 4) == 0) {
        *p += 4;
        return null_value();
    }
    if (**p == 't' && strncmp(*p, "true", 4) == 0) {
        *p += 4;
        return number_value(1.0);
    }
    if (**p == 'f' && strncmp(*p, "false", 5) == 0) {
        *p += 5;
        return number_value(0.0);
    }
    if (**p == '"') {
        (*p)++;
        StringBuffer sb;
        sb_init(&sb);
        while (**p != '\0' && **p != '"') {
            if (**p == '\\') {
                (*p)++;
                if (**p == '"') sb_append(&sb, "\"", 1);
                else if (**p == '\\') sb_append(&sb, "\\", 1);
                else if (**p == '/') sb_append(&sb, "/", 1);
                else if (**p == 'b') sb_append(&sb, "\b", 1);
                else if (**p == 'f') sb_append(&sb, "\f", 1);
                else if (**p == 'n') sb_append(&sb, "\n", 1);
                else if (**p == 'r') sb_append(&sb, "\r", 1);
                else if (**p == 't') sb_append(&sb, "\t", 1);
                else if (**p != '\0') sb_append(&sb, *p, 1);
                if (**p != '\0') (*p)++;
            } else {
                sb_append(&sb, *p, 1);
                (*p)++;
            }
        }
        if (**p == '"') (*p)++;
        else { *err = 1; sb_free(&sb); return null_value(); }
        return make_owned_string_value(parser, token, sb.data, sb.length);
    }
    if (**p == '[') {
        (*p)++;
        List *list = create_list(parser, token);
        skip_json_whitespace(p);
        if (**p == ']') {
            (*p)++;
            Value v = number_value(0.0);
            v.kind = VALUE_LIST;
            v.list = list;
            return v;
        }
        while (**p != '\0') {
            Value item = parse_json_value(parser, token, p, err);
            if (*err) return null_value();
            append_list_item(parser, list, item, token);
            skip_json_whitespace(p);
            if (**p == ',') {
                (*p)++;
                skip_json_whitespace(p);
            } else if (**p == ']') {
                (*p)++;
                break;
            } else {
                *err = 1;
                return null_value();
            }
        }
        Value v = number_value(0.0);
        v.kind = VALUE_LIST;
        v.list = list;
        return v;
    }
    if (**p == '{') {
        (*p)++;
        Dict *dict = create_dict(parser, token);
        skip_json_whitespace(p);
        if (**p == '}') {
            (*p)++;
            Value v = number_value(0.0);
            v.kind = VALUE_DICT;
            v.dict = dict;
            return v;
        }
        while (**p != '\0') {
            skip_json_whitespace(p);
            if (**p != '"') { *err = 1; return null_value(); }
            (*p)++;
            StringBuffer key_sb;
            sb_init(&key_sb);
            while (**p != '\0' && **p != '"') {
                if (**p == '\\') {
                    (*p)++;
                    if (**p == '"') sb_append(&key_sb, "\"", 1);
                    else if (**p == '\\') sb_append(&key_sb, "\\", 1);
                    else if (**p != '\0') sb_append(&key_sb, *p, 1);
                    if (**p != '\0') (*p)++;
                } else {
                    sb_append(&key_sb, *p, 1);
                    (*p)++;
                }
            }
            if (**p == '"') (*p)++;
            else { *err = 1; sb_free(&key_sb); return null_value(); }
            skip_json_whitespace(p);
            if (**p != ':') { *err = 1; sb_free(&key_sb); return null_value(); }
            (*p)++;
            skip_json_whitespace(p);
            Value val = parse_json_value(parser, token, p, err);
            if (*err) { sb_free(&key_sb); return null_value(); }
            dict_set(parser, dict, key_sb.data, key_sb.length, val, token);
            sb_free(&key_sb);
            skip_json_whitespace(p);
            if (**p == ',') {
                (*p)++;
                skip_json_whitespace(p);
            } else if (**p == '}') {
                (*p)++;
                break;
            } else {
                *err = 1;
                return null_value();
            }
        }
        Value v = number_value(0.0);
        v.kind = VALUE_DICT;
        v.dict = dict;
        return v;
    }
    if (**p == '-' || (**p >= '0' && **p <= '9')) {
        char *endptr;
        double d = strtod(*p, &endptr);
        if (endptr == *p) { *err = 1; return null_value(); }
        *p = endptr;
        return number_value(d);
    }
    *err = 1;
    return null_value();
}

Function *resolve_callee_function(Parser *parser, Value func_val)
{
    if (func_val.kind != VALUE_STRING) return NULL;
    char *fn_name = value_to_c_string(parser, func_val);
    if (!fn_name) return NULL;
    Function *fn = find_function_by_name(parser, fn_name, strlen(fn_name));
    free(fn_name);
    return fn;
}

char *generate_uuid_v4(void)
{
    char *uuid = (char *)malloc(37);
    if (!uuid) return NULL;
    unsigned char b[16];
    for (int i = 0; i < 16; i++) {
        b[i] = (unsigned char)(rand() & 0xFF);
    }
    b[6] = (b[6] & 0x0F) | 0x40;
    b[8] = (b[8] & 0x3F) | 0x80;
    sprintf(uuid, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
            b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7],
            b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
    return uuid;
}

char *url_encode(const char *src, size_t len)
{
    StringBuffer sb;
    sb_init(&sb);
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)src[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            sb_append(&sb, (const char *)&c, 1);
        } else {
            char hex[4];
            sprintf(hex, "%%%02X", c);
            sb_append(&sb, hex, 3);
        }
    }
    return sb.data;
}

char *url_decode(const char *src, size_t len)
{
    StringBuffer sb;
    sb_init(&sb);
    size_t i = 0;
    while (i < len) {
        if (src[i] == '+') {
            sb_append(&sb, " ", 1);
            i++;
        } else if (src[i] == '%' && i + 2 < len && isxdigit((unsigned char)src[i + 1]) && isxdigit((unsigned char)src[i + 2])) {
            char hex[3] = { src[i + 1], src[i + 2], '\0' };
            unsigned int c = 0;
            sscanf(hex, "%x", &c);
            unsigned char ch = (unsigned char)c;
            sb_append(&sb, (const char *)&ch, 1);
            i += 3;
        } else {
            sb_append(&sb, &src[i], 1);
            i++;
        }
    }
    return sb.data;
}

int compare_doubles_asc(const void *a, const void *b)
{
    double da = *(const double *)a;
    double db = *(const double *)b;
    if (da < db) return -1;
    if (da > db) return 1;
    return 0;
}

char *path_join(const char *a, size_t a_len, const char *b, size_t b_len)
{
    while (a_len > 0 && (a[a_len - 1] == '/' || a[a_len - 1] == '\\')) a_len--;
    while (b_len > 0 && (*b == '/' || *b == '\\')) { b++; b_len--; }
    char *res = (char *)malloc(a_len + b_len + 2);
    if (!res) return NULL;
    memcpy(res, a, a_len);
    res[a_len] = '/';
    memcpy(res + a_len + 1, b, b_len);
    res[a_len + 1 + b_len] = '\0';
    return res;
}

const char *path_extension(const char *path, size_t len)
{
    for (size_t i = len; i > 0; i--) {
        char c = path[i - 1];
        if (c == '/' || c == '\\') break;
        if (c == '.') return &path[i - 1];
    }
    return "";
}

const char *path_basename(const char *path, size_t len)
{
    for (size_t i = len; i > 0; i--) {
        char c = path[i - 1];
        if (c == '/' || c == '\\') return &path[i];
    }
    return path;
}

char *path_dirname(const char *path, size_t len)
{
    for (size_t i = len; i > 0; i--) {
        char c = path[i - 1];
        if (c == '/' || c == '\\') {
            size_t dlen = i - 1;
            if (dlen == 0) dlen = 1;
            char *d = (char *)malloc(dlen + 1);
            if (!d) return NULL;
            memcpy(d, path, dlen);
            d[dlen] = '\0';
            return d;
        }
    }
    return copy_string(".");
}

char *string_repeat(const char *src, size_t src_len, size_t count, size_t *out_len)
{
    if (count == 0 || src_len == 0) {
        char *r = copy_string("");
        if (out_len) *out_len = 0;
        return r;
    }
    size_t total = src_len * count;
    char *res = (char *)malloc(total + 1);
    if (!res) return NULL;
    for (size_t i = 0; i < count; i++) {
        memcpy(res + i * src_len, src, src_len);
    }
    res[total] = '\0';
    if (out_len) *out_len = total;
    return res;
}

size_t string_count_substring(const char *src, size_t src_len, const char *sub, size_t sub_len)
{
    if (sub_len == 0 || src_len < sub_len) return 0;
    size_t count = 0;
    const char *p = src;
    const char *end = src + src_len - sub_len + 1;
    while (p < end) {
        if (memcmp(p, sub, sub_len) == 0) {
            count++;
            p += sub_len;
        } else {
            p++;
        }
    }
    return count;
}

char *pad_string(const char *src, size_t src_len, size_t target_len, char pad_char, int is_left, size_t *out_len)
{
    if (src_len >= target_len) {
        char *res = (char *)malloc(src_len + 1);
        if (!res) return NULL;
        memcpy(res, src, src_len);
        res[src_len] = '\0';
        if (out_len) *out_len = src_len;
        return res;
    }
    char *res = (char *)malloc(target_len + 1);
    if (!res) return NULL;
    size_t pad_amount = target_len - src_len;
    if (is_left) {
        memset(res, pad_char, pad_amount);
        memcpy(res + pad_amount, src, src_len);
    } else {
        memcpy(res, src, src_len);
        memset(res + src_len, pad_char, pad_amount);
    }
    res[target_len] = '\0';
    if (out_len) *out_len = target_len;
    return res;
}

char *hex_to_string(const char *hex, size_t len, size_t *out_len)
{
    if (len % 2 != 0) return NULL;
    size_t result_len = len / 2;
    char *out = (char *)malloc(result_len + 1);
    if (!out) return NULL;
    for (size_t i = 0; i < result_len; i++) {
        char buf[3] = { hex[i * 2], hex[i * 2 + 1], '\0' };
        if (!isxdigit((unsigned char)buf[0]) || !isxdigit((unsigned char)buf[1])) {
            free(out);
            return NULL;
        }
        unsigned int byte_val = 0;
        sscanf(buf, "%x", &byte_val);
        out[i] = (char)byte_val;
    }
    out[result_len] = '\0';
    if (out_len) *out_len = result_len;
    return out;
}

Value read_file_lines(Parser *parser, Token name, const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return null_value();
    List *list = create_list(parser, name);
    StringBuffer line;
    sb_init(&line);
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\r') {
            int next = fgetc(f);
            if (next != '\n' && next != EOF) ungetc(next, f);
            Value lv = make_owned_string_value(parser, name, line.data ? line.data : copy_string(""), line.length);
            append_list_item(parser, list, lv, name);
            sb_init(&line);
        } else if (c == '\n') {
            Value lv = make_owned_string_value(parser, name, line.data ? line.data : copy_string(""), line.length);
            append_list_item(parser, list, lv, name);
            sb_init(&line);
        } else {
            char ch = (char)c;
            sb_append(&line, &ch, 1);
        }
    }
    if (line.length > 0) {
        Value lv = make_owned_string_value(parser, name, line.data ? line.data : copy_string(""), line.length);
        append_list_item(parser, list, lv, name);
    } else {
        sb_free(&line);
    }
    fclose(f);
    Value res = number_value(0.0);
    res.kind = VALUE_LIST;
    res.list = list;
    return res;
}

Value parse_csv_string(Parser *parser, Token name, const char *csv, size_t len)
{
    List *rows = create_list(parser, name);
    size_t i = 0;
    while (i < len) {
        if (csv[i] == '\r' || csv[i] == '\n') {
            i++;
            continue;
        }
        List *row = create_list(parser, name);
        while (i < len && csv[i] != '\r' && csv[i] != '\n') {
            StringBuffer field;
            sb_init(&field);
            if (csv[i] == '"') {
                i++;
                while (i < len) {
                    if (csv[i] == '"') {
                        if (i + 1 < len && csv[i + 1] == '"') {
                            sb_append(&field, "\"", 1);
                            i += 2;
                        } else {
                            i++;
                            break;
                        }
                    } else {
                        sb_append(&field, &csv[i], 1);
                        i++;
                    }
                }
                while (i < len && csv[i] != ',' && csv[i] != '\r' && csv[i] != '\n') {
                    i++;
                }
            } else {
                while (i < len && csv[i] != ',' && csv[i] != '\r' && csv[i] != '\n') {
                    sb_append(&field, &csv[i], 1);
                    i++;
                }
            }
            Value col_val = make_owned_string_value(parser, name, field.data ? field.data : copy_string(""), field.length);
            append_list_item(parser, row, col_val, name);
            if (i < len && csv[i] == ',') {
                i++;
                if (i == len || csv[i] == '\r' || csv[i] == '\n') {
                    Value empty_val = make_owned_string_value(parser, name, copy_string(""), 0);
                    append_list_item(parser, row, empty_val, name);
                }
            }
        }
        Value row_val = number_value(0.0);
        row_val.kind = VALUE_LIST;
        row_val.list = row;
        append_list_item(parser, rows, row_val, name);
        if (i < len && csv[i] == '\r') i++;
        if (i < len && csv[i] == '\n') i++;
    }
    Value result = number_value(0.0);
    result.kind = VALUE_LIST;
    result.list = rows;
    return result;
}

/* --- v1.1.0 Helper Functions: Process, INI, Env, HTTP, Vectors, ML, Search --- */

char *run_curl_command(const char *cmd)
{
#if defined(_WIN32)
    FILE *fp = _popen(cmd, "rb");
#else
    FILE *fp = popen(cmd, "r");
#endif
    if (!fp) return NULL;
    size_t cap = 4096;
    size_t len = 0;
    char *buf = (char *)malloc(cap);
    if (!buf) {
#if defined(_WIN32)
        _pclose(fp);
#else
        pclose(fp);
#endif
        return NULL;
    }
    size_t n;
    while ((n = fread(buf + len, 1, cap - len - 1, fp)) > 0) {
        len += n;
        if (len + 1024 >= cap) {
            cap *= 2;
            char *new_buf = (char *)realloc(buf, cap);
            if (!new_buf) { break; }
            buf = new_buf;
        }
    }
    buf[len] = '\0';
#if defined(_WIN32)
    _pclose(fp);
#else
    pclose(fp);
#endif
    return buf;
}

char *expand_env_string(const char *src, size_t len)
{
    StringBuffer sb;
    sb_init(&sb);
    size_t i = 0;
    while (i < len) {
        if (src[i] == '$') {
            i++;
            if (i < len && src[i] == '{') {
                i++;
                size_t start = i;
                while (i < len && src[i] != '}') i++;
                size_t var_len = i - start;
                char var_name[256];
                if (var_len < sizeof(var_name)) {
                    memcpy(var_name, src + start, var_len);
                    var_name[var_len] = '\0';
                    const char *val = getenv(var_name);
                    if (val) sb_append(&sb, val, strlen(val));
                }
                if (i < len && src[i] == '}') i++;
            } else {
                size_t start = i;
                while (i < len && (isalnum((unsigned char)src[i]) || src[i] == '_')) i++;
                size_t var_len = i - start;
                char var_name[256];
                if (var_len > 0 && var_len < sizeof(var_name)) {
                    memcpy(var_name, src + start, var_len);
                    var_name[var_len] = '\0';
                    const char *val = getenv(var_name);
                    if (val) sb_append(&sb, val, strlen(val));
                }
            }
        } else {
            sb_append(&sb, &src[i], 1);
            i++;
        }
    }
    return sb.data ? sb.data : copy_string("");
}

Value ini_parse_string(Parser *parser, Token token, const char *ini, size_t len)
{
    Dict *root = create_dict(parser, token);
    Dict *current_section = root;
    size_t i = 0;
    while (i < len) {
        while (i < len && (ini[i] == ' ' || ini[i] == '\t')) i++;
        if (i >= len) break;
        if (ini[i] == '\r' || ini[i] == '\n') {
            i++;
            continue;
        }
        if (ini[i] == ';' || ini[i] == '#') {
            while (i < len && ini[i] != '\r' && ini[i] != '\n') i++;
            continue;
        }
        if (ini[i] == '[') {
            i++;
            size_t sec_start = i;
            while (i < len && ini[i] != ']' && ini[i] != '\r' && ini[i] != '\n') i++;
            size_t sec_len = i - sec_start;
            while (sec_len > 0 && (ini[sec_start + sec_len - 1] == ' ' || ini[sec_start + sec_len - 1] == '\t')) sec_len--;
            if (i < len && ini[i] == ']') i++;
            while (i < len && ini[i] != '\r' && ini[i] != '\n') i++;

            char sec_name[256];
            if (sec_len >= sizeof(sec_name)) sec_len = sizeof(sec_name) - 1;
            memcpy(sec_name, ini + sec_start, sec_len);
            sec_name[sec_len] = '\0';

            Dict *sec_dict = create_dict(parser, token);
            Value sec_val = number_value(0.0);
            sec_val.kind = VALUE_DICT;
            sec_val.dict = sec_dict;
            dict_set(parser, root, sec_name, sec_len, sec_val, token);
            current_section = sec_dict;
            continue;
        }
        size_t key_start = i;
        while (i < len && ini[i] != '=' && ini[i] != ':' && ini[i] != '\r' && ini[i] != '\n') i++;
        if (i >= len || ini[i] == '\r' || ini[i] == '\n') {
            continue;
        }
        size_t key_len = i - key_start;
        while (key_len > 0 && (ini[key_start + key_len - 1] == ' ' || ini[key_start + key_len - 1] == '\t')) key_len--;
        i++;
        while (i < len && (ini[i] == ' ' || ini[i] == '\t')) i++;
        size_t val_start = i;
        while (i < len && ini[i] != '\r' && ini[i] != '\n') i++;
        size_t val_len = i - val_start;
        while (val_len > 0 && (ini[val_start + val_len - 1] == ' ' || ini[val_start + val_len - 1] == '\t')) val_len--;

        if (val_len >= 2 && ((ini[val_start] == '"' && ini[val_start + val_len - 1] == '"') ||
                             (ini[val_start] == '\'' && ini[val_start + val_len - 1] == '\''))) {
            val_start++;
            val_len -= 2;
        }

        char key_name[256];
        if (key_len >= sizeof(key_name)) key_len = sizeof(key_name) - 1;
        memcpy(key_name, ini + key_start, key_len);
        key_name[key_len] = '\0';

        char *val_str = (char *)malloc(val_len + 1);
        if (val_str) {
            memcpy(val_str, ini + val_start, val_len);
            val_str[val_len] = '\0';
            Value v = make_owned_string_value(parser, token, val_str, val_len);
            dict_set(parser, current_section, key_name, key_len, v, token);
        }
    }
    Value res = number_value(0.0);
    res.kind = VALUE_DICT;
    res.dict = root;
    return res;
}

double vector_dot_product(const List *a, const List *b)
{
    double sum = 0.0;
    size_t n = a->count < b->count ? a->count : b->count;
    for (size_t i = 0; i < n; i++) {
        if (a->items[i].kind == VALUE_NUMBER && b->items[i].kind == VALUE_NUMBER) {
            sum += a->items[i].number * b->items[i].number;
        }
    }
    return sum;
}

double vector_norm(const List *a)
{
    double sum = 0.0;
    for (size_t i = 0; i < a->count; i++) {
        if (a->items[i].kind == VALUE_NUMBER) {
            sum += a->items[i].number * a->items[i].number;
        }
    }
    return sqrt(sum);
}

double vector_cosine_similarity(const List *a, const List *b)
{
    double dot = vector_dot_product(a, b);
    double na = vector_norm(a);
    double nb = vector_norm(b);
    if (na == 0.0 || nb == 0.0) return 0.0;
    return dot / (na * nb);
}

double vector_euclidean_distance(const List *a, const List *b)
{
    double sum = 0.0;
    size_t n = a->count < b->count ? a->count : b->count;
    for (size_t i = 0; i < n; i++) {
        if (a->items[i].kind == VALUE_NUMBER && b->items[i].kind == VALUE_NUMBER) {
            double diff = a->items[i].number - b->items[i].number;
            sum += diff * diff;
        }
    }
    return sqrt(sum);
}

Value ml_linear_regression(Parser *parser, Token token, const List *x, const List *y)
{
    size_t n = x->count < y->count ? x->count : y->count;
    if (n < 2) {
        return null_value();
    }
    double sum_x = 0.0, sum_y = 0.0;
    for (size_t i = 0; i < n; i++) {
        sum_x += x->items[i].number;
        sum_y += y->items[i].number;
    }
    double mean_x = sum_x / (double)n;
    double mean_y = sum_y / (double)n;
    double num = 0.0, den = 0.0;
    for (size_t i = 0; i < n; i++) {
        double dx = x->items[i].number - mean_x;
        double dy = y->items[i].number - mean_y;
        num += dx * dy;
        den += dx * dx;
    }
    double slope = den != 0.0 ? num / den : 0.0;
    double intercept = mean_y - slope * mean_x;

    double ss_res = 0.0, ss_tot = 0.0;
    for (size_t i = 0; i < n; i++) {
        double y_pred = slope * x->items[i].number + intercept;
        double res = y->items[i].number - y_pred;
        double tot = y->items[i].number - mean_y;
        ss_res += res * res;
        ss_tot += tot * tot;
    }
    double r2 = ss_tot != 0.0 ? (1.0 - (ss_res / ss_tot)) : 1.0;

    Dict *d = create_dict(parser, token);
    dict_set(parser, d, "dhal", 4, number_value(slope), token);
    dict_set(parser, d, "slope", 5, number_value(slope), token);
    dict_set(parser, d, "antarched", 9, number_value(intercept), token);
    dict_set(parser, d, "intercept", 9, number_value(intercept), token);
    dict_set(parser, d, "r2", 2, number_value(r2), token);

    Value res = number_value(0.0);
    res.kind = VALUE_DICT;
    res.dict = d;
    return res;
}

Value ml_kmeans_clustering(Parser *parser, Token token, const List *data, size_t k, size_t max_iters)
{
    if (data->count == 0 || k == 0) return null_value();
    if (k > data->count) k = data->count;
    if (max_iters == 0) max_iters = 50;

    size_t n = data->count;
    int is_multidim = (data->items[0].kind == VALUE_LIST);
    size_t dim = is_multidim ? data->items[0].list->count : 1;

    double *centroids = (double *)calloc(k * dim, sizeof(double));
    int *cluster_assignments = (int *)calloc(n, sizeof(int));
    if (!centroids || !cluster_assignments) {
        free(centroids); free(cluster_assignments);
        return null_value();
    }

    for (size_t c = 0; c < k; c++) {
        size_t pt_idx = (c * n) / k;
        if (is_multidim) {
            List *pt = data->items[pt_idx].list;
            for (size_t d = 0; d < dim; d++) {
                centroids[c * dim + d] = (d < pt->count && pt->items[d].kind == VALUE_NUMBER) ? pt->items[d].number : 0.0;
            }
        } else {
            centroids[c] = (data->items[pt_idx].kind == VALUE_NUMBER) ? data->items[pt_idx].number : 0.0;
        }
    }

    for (size_t iter = 0; iter < max_iters; iter++) {
        int changed = 0;
        for (size_t i = 0; i < n; i++) {
            double best_dist = 1e30;
            int best_c = 0;
            for (size_t c = 0; c < k; c++) {
                double dist_sq = 0.0;
                if (is_multidim) {
                    List *pt = data->items[i].list;
                    for (size_t d = 0; d < dim; d++) {
                        double val = (d < pt->count && pt->items[d].kind == VALUE_NUMBER) ? pt->items[d].number : 0.0;
                        double diff = val - centroids[c * dim + d];
                        dist_sq += diff * diff;
                    }
                } else {
                    double val = (data->items[i].kind == VALUE_NUMBER) ? data->items[i].number : 0.0;
                    double diff = val - centroids[c];
                    dist_sq += diff * diff;
                }
                if (dist_sq < best_dist) {
                    best_dist = dist_sq;
                    best_c = (int)c;
                }
            }
            if (cluster_assignments[i] != best_c) {
                cluster_assignments[i] = best_c;
                changed = 1;
            }
        }
        if (!changed) break;

        double *new_centroids = (double *)calloc(k * dim, sizeof(double));
        size_t *counts = (size_t *)calloc(k, sizeof(size_t));
        if (new_centroids && counts) {
            for (size_t i = 0; i < n; i++) {
                int c = cluster_assignments[i];
                counts[c]++;
                if (is_multidim) {
                    List *pt = data->items[i].list;
                    for (size_t d = 0; d < dim; d++) {
                        double val = (d < pt->count && pt->items[d].kind == VALUE_NUMBER) ? pt->items[d].number : 0.0;
                        new_centroids[c * dim + d] += val;
                    }
                } else {
                    double val = (data->items[i].kind == VALUE_NUMBER) ? data->items[i].number : 0.0;
                    new_centroids[c] += val;
                }
            }
            for (size_t c = 0; c < k; c++) {
                if (counts[c] > 0) {
                    for (size_t d = 0; d < dim; d++) {
                        centroids[c * dim + d] = new_centroids[c * dim + d] / (double)counts[c];
                    }
                }
            }
            free(new_centroids);
            free(counts);
        }
    }

    List *centroids_list = create_list(parser, token);
    for (size_t c = 0; c < k; c++) {
        if (is_multidim) {
            List *c_pt = create_list(parser, token);
            for (size_t d = 0; d < dim; d++) {
                append_list_item(parser, c_pt, number_value(centroids[c * dim + d]), token);
            }
            Value v = number_value(0.0);
            v.kind = VALUE_LIST;
            v.list = c_pt;
            append_list_item(parser, centroids_list, v, token);
        } else {
            append_list_item(parser, centroids_list, number_value(centroids[c]), token);
        }
    }

    List *clusters_list = create_list(parser, token);
    for (size_t i = 0; i < n; i++) {
        append_list_item(parser, clusters_list, number_value((double)cluster_assignments[i]), token);
    }

    free(centroids);
    free(cluster_assignments);

    Dict *res_dict = create_dict(parser, token);
    Value v_cent = number_value(0.0); v_cent.kind = VALUE_LIST; v_cent.list = centroids_list;
    Value v_clus = number_value(0.0); v_clus.kind = VALUE_LIST; v_clus.list = clusters_list;
    dict_set(parser, res_dict, "centroids", 9, v_cent, token);
    dict_set(parser, res_dict, "clusters", 8, v_clus, token);

    Value result = number_value(0.0);
    result.kind = VALUE_DICT;
    result.dict = res_dict;
    return result;
}

void format_value_to_sb(Parser *parser, Value value, StringBuffer *sb, List **ancestors, size_t depth)
{
    if (value.kind == VALUE_STRING) {
        if (value.owned_string != NULL) {
            sb_append(sb, value.owned_string, value.string_length);
        } else {
            char *s = value_to_c_string(parser, value);
            if (s) {
                sb_append(sb, s, strlen(s));
                free(s);
            }
        }
    } else if (value.kind == VALUE_NUMBER) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%.15g", value.number);
        sb_append(sb, buf, strlen(buf));
    } else if (value.kind == VALUE_NULL) {
        sb_append(sb, "nakamo", 6);
    } else if (value.kind == VALUE_LIST) {
        if (depth >= 256) { sb_append(sb, "[]", 2); return; }
        for (size_t i = 0; i < depth; i++) {
            if (ancestors[i] == value.list) {
                sb_append(sb, "<cycle>", 7);
                return;
            }
        }
        ancestors[depth] = value.list;
        sb_append(sb, "[", 1);
        for (size_t i = 0; i < value.list->count; i++) {
            if (i > 0) sb_append(sb, ", ", 2);
            format_value_to_sb(parser, value.list->items[i], sb, ancestors, depth + 1);
        }
        sb_append(sb, "]", 1);
    } else if (value.kind == VALUE_DICT) {
        if (depth >= 256) { sb_append(sb, "{}", 2); return; }
        sb_append(sb, "{", 1);
        for (size_t i = 0; i < value.dict->count; i++) {
            if (i > 0) sb_append(sb, ", ", 2);
            sb_append(sb, value.dict->entries[i].key, value.dict->entries[i].key_length);
            sb_append(sb, ": ", 2);
            format_value_to_sb(parser, value.dict->entries[i].value, sb, ancestors, depth + 1);
        }
        sb_append(sb, "}", 1);
    }
}

#ifdef _WIN32
#define STR_ICMP _stricmp
#define STR_NICMP _strnicmp
#else
#define STR_ICMP strcasecmp
#define STR_NICMP strncasecmp
#endif

static void gj_sha1_transform(uint32_t state[5], const unsigned char buffer[64])
{
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3], e = state[4];
    uint32_t w[80];
    for (int i = 0; i < 16; i++) {
        w[i] = ((uint32_t)buffer[i * 4] << 24) |
               ((uint32_t)buffer[i * 4 + 1] << 16) |
               ((uint32_t)buffer[i * 4 + 2] << 8) |
               ((uint32_t)buffer[i * 4 + 3]);
    }
    for (int i = 16; i < 80; i++) {
        w[i] = SHA1_ROTL(1, w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]);
    }

    for (int i = 0; i < 80; i++) {
        uint32_t f, k;
        if (i < 20) {
            f = (b & c) | ((~b) & d);
            k = 0x5A827999;
        } else if (i < 40) {
            f = b ^ c ^ d;
            k = 0x6ED9EBA1;
        } else if (i < 60) {
            f = (b & c) | (b & d) | (c & d);
            k = 0x8F1BBCDC;
        } else {
            f = b ^ c ^ d;
            k = 0xCA62C1D6;
        }
        uint32_t temp = SHA1_ROTL(5, a) + f + e + k + w[i];
        e = d;
        d = c;
        c = SHA1_ROTL(30, b);
        b = a;
        a = temp;
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}

void gj_sha1_init(GJ_SHA1_CTX *context)
{
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
    context->state[4] = 0xC3D2E1F0;
    context->count[0] = context->count[1] = 0;
}

void gj_sha1_update(GJ_SHA1_CTX *context, const unsigned char *data, size_t len)
{
    size_t i = 0, j = (context->count[0] >> 3) & 63;
    if ((context->count[0] += (uint32_t)(len << 3)) < (uint32_t)(len << 3))
        context->count[1]++;
    context->count[1] += (uint32_t)(len >> 29);
    if ((j + len) > 63) {
        memcpy(&context->buffer[j], data, (i = 64 - j));
        gj_sha1_transform(context->state, context->buffer);
        for (; i + 63 < len; i += 64) {
            gj_sha1_transform(context->state, &data[i]);
        }
        j = 0;
    }
    memcpy(&context->buffer[j], &data[i], len - i);
}

void gj_sha1_final(unsigned char digest[20], GJ_SHA1_CTX *context)
{
    unsigned char finalcount[8];
    for (int i = 0; i < 8; i++) {
        finalcount[i] = (unsigned char)((context->count[(i >= 4 ? 0 : 1)] >> ((3 - (i & 3)) * 8)) & 255);
    }
    unsigned char c = 0x80;
    gj_sha1_update(context, &c, 1);
    while ((context->count[0] & 504) != 448) {
        c = 0x00;
        gj_sha1_update(context, &c, 1);
    }
    gj_sha1_update(context, finalcount, 8);
    for (int i = 0; i < 20; i++) {
        digest[i] = (unsigned char)((context->state[i >> 2] >> ((3 - (i & 3)) * 8)) & 255);
    }
}
Value gj_string(Parser *parser, Token name, const char *s)
{
    if (!s) return null_value();
    size_t len = strlen(s);
    return make_owned_string_value(parser, name, copy_string(s), len);
}

Value gj_dict(Dict *d)
{
    Value v = number_value(0.0);
    v.kind = VALUE_DICT;
    v.dict = d;
    return v;
}

Value gj_list(List *l)
{
    Value v = number_value(0.0);
    v.kind = VALUE_LIST;
    v.list = l;
    return v;
}

void gj_dict_set(Parser *parser, Dict *d, const char *key, Value val, Token token)
{
    if (d && key) {
        dict_set(parser, d, key, strlen(key), val, token);
    }
}

Value gj_dict_get(Dict *d, const char *key)
{
    if (!d || !key) return null_value();
    Value *v = dict_get(d, key, strlen(key));
    return v ? *v : null_value();
}

void v47_mkdir_p(const char *path) {
    char buf[1024];
    size_t len;
    if (!path || !path[0]) return;
    snprintf(buf, sizeof(buf), "%s", path);
    len = strlen(buf);
    for (size_t i = 1; i < len; i++) {
        if (buf[i] == '/' || buf[i] == '\\') {
            char saved = buf[i];
            buf[i] = '\0';
            if (!(i == 2 && buf[1] == ':')) {
#ifdef _WIN32
                _mkdir(buf);
#else
                mkdir(buf, 0755);
#endif
            }
            buf[i] = saved;
        }
    }
#ifdef _WIN32
    _mkdir(buf);
#else
    mkdir(buf, 0755);
#endif
}

int v47_write_file_text(const char *path, const char *content) {
    char dir[1024];
    const char *last_slash = NULL;
    FILE *f;
    if (!path || !content) return 0;
    for (const char *p = path; *p; p++) {
        if (*p == '/' || *p == '\\') last_slash = p;
    }
    if (last_slash && (size_t)(last_slash - path) < sizeof(dir)) {
        size_t dlen = (size_t)(last_slash - path);
        memcpy(dir, path, dlen);
        dir[dlen] = '\0';
        v47_mkdir_p(dir);
    }
    f = fopen(path, "wb");
    if (!f) return 0;
    fwrite(content, 1, strlen(content), f);
    fclose(f);
    return 1;
}

char *v47_read_file_text(const char *path, size_t *out_len) {
    FILE *f;
    long sz;
    char *buf;
    size_t n;
    if (!path) return NULL;
    f = fopen(path, "rb");
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    sz = ftell(f);
    if (sz < 0) { fclose(f); return NULL; }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return NULL; }
    buf = (char *)malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return NULL; }
    n = fread(buf, 1, (size_t)sz, f);
    buf[n] = '\0';
    fclose(f);
    if (out_len) *out_len = n;
    return buf;
}
char *copy_string(const char *text)
{
    size_t length = strlen(text);
    char *copy;
    if (length == (size_t)-1) {
        return NULL;
    }
    copy = (char *)malloc(length + 1);
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

