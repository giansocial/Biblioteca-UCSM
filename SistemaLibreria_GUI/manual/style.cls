\NeedsTeXFormat{LaTeX2e}
\ProvidesClass{style}
\LoadClass[11pt]{article}
\RequirePackage{fullpage}
\RequirePackage[spanish, es-noshorthands]{babel}
\RequirePackage[letterpaper, left=3cm, right=3cm,top=2.5cm,bottom=2.5cm,margin=2cm]{geometry}
\selectlanguage{spanish}

%----------------------------- TEXTO ---------------------------
\RequirePackage{fontspec}
\RequirePackage{parskip}
\RequirePackage{setspace}
\setstretch{1.15}
\RequirePackage{xspace}
\RequirePackage{lscape}
\RequirePackage{dirtytalk}
\RequirePackage{ulem}
\RequirePackage{bold-extra}
\RequirePackage{textcomp}
\RequirePackage{inputenc}
\RequirePackage{mfirstuc}
\RequirePackage{microtype}
\RequirePackage{fancyhdr}
\pagestyle{fancy}
\RequirePackage[absolute,overlay]{textpos}
\RequirePackage{soul}
%--------------------------- IMAGENES ---------------------------
\RequirePackage{threeparttable}
\RequirePackage{float}
\RequirePackage{graphicx}
\RequirePackage{epsfig}
\RequirePackage{caption}
\RequirePackage{subcaption}
\RequirePackage{tikz}
\RequirePackage{wrapfig}
%---------------------------- TABLAS ----------------------------
\RequirePackage{tabularx}
\RequirePackage{booktabs}
%---------------------------- CODIGO ----------------------------
\RequirePackage{listings}
%----------------------------- COLOR ----------------------------
\RequirePackage{color}
\RequirePackage[dvipsnames]{xcolor}
%----------------------------- OTROS ----------------------------
\RequirePackage[most]{tcolorbox}
\RequirePackage{ifthen}
\RequirePackage[shortlabels]{enumitem}
\RequirePackage{dirtree}
\RequirePackage[colorlinks=true, linkcolor=black, urlcolor=blue]{hyperref}
\RequirePackage{multicol}
\RequirePackage[per-mode = symbol]{siunitx}
\RequirePackage{commath}
\urlstyle{same}
\RequirePackage{pdfpages}
\RequirePackage{titlesec}
\RequirePackage{longtable}
\RequirePackage{lipsum}
\RequirePackage{array}
\RequirePackage{etoolbox}
\RequirePackage{framed}
\RequirePackage{placeins}
\RequirePackage{fontawesome5}

%--- tikz library
\usetikzlibrary{shapes.geometric, calc, automata, positioning, arrows}

%%%%%%%%%%%%%%%%%%%%%%% COLORES %%%%%%%%%%%%%%%%%%%%%%%
\definecolor{azulmedio}{RGB}{2,112,193}
\definecolor{grisoscuro}{RGB}{118,113,113}
\definecolor{amarillooro}{RGB}{255, 215, 0}
\definecolor{azulclaro}{RGB}{199,234,253}
\definecolor{rojoclaro}{RGB}{211, 47, 47}
\definecolor{cian}{RGB}{0,173,239}
\definecolor{deepblue}{rgb}{0,0,0.5}
\definecolor{deepred}{rgb}{0.6,0,0}
\definecolor{codegreen}{rgb}{0,0.6,0}
\definecolor{grey}{RGB}{128,128,128}
\definecolor{silver}{RGB}{169,169,169}
\definecolor{codepurple}{rgb}{0.58,0,0.82}
\definecolor{backcolour}{rgb}{0.95,0.95,0.92}
\definecolor{RoyalBlue}{RGB}{2,112,193}

% Portada colores
\definecolor{bgred}{RGB}{20,68,36}
\definecolor{patternred}{RGB}{34,88,52}
\definecolor{hexfill}{RGB}{42,95,58}
\definecolor{labelcol}{RGB}{192,160,78}

% Custom tcolorbox colores
\definecolor{infocolor}{RGB}{52, 152, 219}
\definecolor{successcolor}{RGB}{46, 204, 113}
\definecolor{warningcolor}{RGB}{241, 196, 15}
\definecolor{dangercolor}{RGB}{231, 76, 60}
\definecolor{consolecolor}{RGB}{44, 62, 80}
\definecolor{tipcolor}{RGB}{155, 89, 182}

%%%%%%%%%%%%%%%%%%%%%%% ENCABEZADO %%%%%%%%%%%%%%%%%%%%%%%
\renewcommand{\headrulewidth}{0pt}
\renewcommand{\footrulewidth}{0pt}
\setlength\headheight{61.3pt}
\addtolength{\textheight}{-50.0pt}

%%%%%%%%%%%%%%%%%%%%%%% TITULOS %%%%%%%%%%%%%%%%%%%%%%%
\titleformat{\section}[hang]
    {}
    {\color{black}\LARGE\bfseries \thesection . \ }{0pt}
    {\color{black}\LARGE\bfseries}
\titleformat{\subsection}[hang]
    {}
    {\color{black}\Large\bfseries \thesubsection. \ }{0pt}
    {\color{black}\Large\bfseries}
\titleformat{\subsubsection}[hang]
    {}
    {\color{black}\large\bfseries \thesubsubsection. \ }{0pt}
    {\color{black}\large\bfseries}

% Configuracion imagenes
\newcommand{\fig}[4][\relax]{
  \begin{figure}[H]
    \centering
    \begin{measuredfigure}
        \ifx\relax#1\else\label{img:#1}\fi
        \ifx\relax#2\else\caption{#2}\fi
        \includegraphics[#3]{#4}%
    \end{measuredfigure}
  \end{figure}%
}

%%%%%%%%%%%%%%%%%%%%%%% CODIGO %%%%%%%%%%%%%%%%%%%%%%%
\lstdefinestyle{mystyle}{
    backgroundcolor=\color{backcolour},
    commentstyle=\color{codegreen},
    keywordstyle=\color{magenta},
    numberstyle=\tiny\color{grey},
    rulecolor=\color{black},
    stringstyle=\color{codepurple},
    basicstyle=\ttfamily\footnotesize,
    frame=single,
    breakatwhitespace=false,
    breaklines=true,
    captionpos=b,
    keepspaces=true,
    numbers=left,
    numbersep=5pt,
    showspaces=false,
    showstringspaces=false,
    showtabs=false,
    tabsize=2,
}

\lstdefinestyle{cppstyle}{
    language=C++,
    backgroundcolor=\color{backcolour},
    commentstyle=\color{codegreen}\itshape,
    keywordstyle=\color{deepblue}\bfseries,
    numberstyle=\tiny\color{grey},
    stringstyle=\color{codepurple},
    basicstyle=\ttfamily\scriptsize,
    frame=single,
    breaklines=true,
    captionpos=b,
    keepspaces=true,
    numbers=left,
    numbersep=5pt,
    showstringspaces=false,
    tabsize=2,
    morekeywords={override, nullptr, unique_ptr, shared_ptr, make_unique, make_shared, string, vector, size_t, auto, constexpr},
}

%%%%%%%%%%%%%%%%%%%%%%% TCOLORBOX %%%%%%%%%%%%%%%%%%%%%%%
\newtcolorbox{infobox}[1][]{
    enhanced, breakable,
    colback=infocolor!5, colframe=infocolor,
    fonttitle=\bfseries,
    title={\faInfoCircle\hspace{0.5em}#1},
    attach boxed title to top left={yshift=-2mm, xshift=4mm},
    boxed title style={colback=infocolor, colframe=infocolor},
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

\newtcolorbox{successbox}[1][]{
    enhanced, breakable,
    colback=successcolor!5, colframe=successcolor,
    fonttitle=\bfseries,
    title={\faCheckCircle\hspace{0.5em}#1},
    attach boxed title to top left={yshift=-2mm, xshift=4mm},
    boxed title style={colback=successcolor, colframe=successcolor},
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

\newtcolorbox{warningbox}[1][]{
    enhanced, breakable,
    colback=warningcolor!5, colframe=warningcolor!80!black,
    fonttitle=\bfseries,
    title={\faExclamationTriangle\hspace{0.5em}#1},
    attach boxed title to top left={yshift=-2mm, xshift=4mm},
    boxed title style={colback=warningcolor, colframe=warningcolor},
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

\newtcolorbox{dangerbox}[1][]{
    enhanced, breakable,
    colback=dangercolor!5, colframe=dangercolor,
    fonttitle=\bfseries,
    title={\faTimesCircle\hspace{0.5em}#1},
    attach boxed title to top left={yshift=-2mm, xshift=4mm},
    boxed title style={colback=dangercolor, colframe=dangercolor},
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

\newtcolorbox{consolebox}[1][Terminal]{
    enhanced, breakable,
    colback=consolecolor!95, colframe=consolecolor,
    fonttitle=\bfseries\color{white},
    title={\faTerminal\hspace{0.5em}#1},
    coltitle=white,
    coltext=white,
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

\newtcolorbox{tipbox}[1][]{
    enhanced, breakable,
    colback=tipcolor!5, colframe=tipcolor,
    fonttitle=\bfseries,
    title={\faLightbulb\hspace{0.5em}#1},
    attach boxed title to top left={yshift=-2mm, xshift=4mm},
    boxed title style={colback=tipcolor, colframe=tipcolor},
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

\newtcolorbox{stepsbox}[1][]{
    enhanced, breakable,
    colback=white, colframe=azulmedio,
    fonttitle=\bfseries,
    title={\faListOl\hspace{0.5em}#1},
    attach boxed title to top left={yshift=-2mm, xshift=4mm},
    boxed title style={colback=azulmedio, colframe=azulmedio},
    left=4mm, right=4mm, top=4mm, bottom=4mm,
    arc=2mm
}

%%%%%%%%%%%%%%%%%%%%%%% CAPTION %%%%%%%%%%%%%%%%%%%%%%%
\captionsetup[table]{format=plain, textfont=it, font=small, justification=raggedright, labelfont=bf,labelsep=newline, skip=1pt, singlelinecheck=false}
\captionsetup[figure]{format=plain, textfont=it, font=small, justification=raggedright, labelfont=bf,labelsep=newline, skip=1pt, singlelinecheck=false}

%%%%%%%%%%%%%%%%%%%%%%% EXTRA %%%%%%%%%%%%%%%%%%%%%%%
\hfuzz=\maxdimen
\hbadness=10000

\providecommand{\tightlist}{%
  \setlength{\itemsep}{0pt}\setlength{\parskip}{0pt}}
