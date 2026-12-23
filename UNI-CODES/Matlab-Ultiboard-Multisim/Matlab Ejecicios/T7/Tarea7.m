function varargout = Tarea7(varargin)
    % Esta es la función principal para la interfaz. Configura el estado de la interfaz
    gui_Singleton = 1;
    gui_State = struct('gui_Name', mfilename, ...
                       'gui_Singleton', gui_Singleton, ...
                       'gui_OpeningFcn', @Tarea7_OpeningFcn, ...
                       'gui_OutputFcn', @Tarea7_OutputFcn, ...
                       'gui_LayoutFcn', [], ...
                       'gui_Callback', []);
    if nargin && ischar(varargin{1})
        gui_State.gui_Callback = str2func(varargin{1});
    end

    if nargout
        [varargout{1:nargout}] = gui_mainfcn(gui_State, varargin{:});
    else
        gui_mainfcn(gui_State, varargin{:});
    end
end

function Tarea7_OpeningFcn(hObject, eventdata, handles, varargin)
    % Esta función se ejecuta justo antes de que la GUI se haga visible.
    handles.output = hObject;

    % Actualizar la estructura handles
    guidata(hObject, handles);
end

function varargout = Tarea7_OutputFcn(hObject, eventdata, handles)
    % Esta función devuelve la salida de la interfaz a la línea de comandos.
    varargout{1} = handles.output;
end

function BotonGraficar_Callback(hObject, eventdata, handles)
    % Esta función se ejecuta cuando se presiona el botón 'Graficar'.
    % Limpiar los ejes y establecer los límites de los ejes
    axis(handles.Pantalla); % Ajustar los límites de los ejes
    cla;

    % Obtener el valor seleccionado del menú desplegable
    Indexor = get(handles.Menu1, 'Value');

    % Obtener los valores de amplitud y frecuencia de las cajas de edición
    amplitud = str2double(get(handles.editAmplitud, 'String'));
    frecuencia = str2double(get(handles.editFrecuencia, 'String'));

    % Verificar que los valores no sean NaN (no numéricos)
    if isnan(amplitud) || isnan(frecuencia)
        errordlg('Por favor, introduce valores numéricos válidos para la amplitud y la frecuencia.', 'Error de entrada');
        return;
    end

    % Graficar según el valor seleccionado
    switch Indexor
        case 1
            i = 1:1:1024;
            seno = amplitud * sin(2 * pi * frecuencia * i / 1024);
            plot(i, seno, '-m');
            grid on;
        case 2
            i = 1:1:1024;
            coseno = amplitud * cos(2 * pi * frecuencia * i / 1024);
            plot(i, coseno, '-r');
            grid on;
        case 3
            i = 1:1:1024;
            tri = amplitud * sawtooth(2 * pi * frecuencia * i / 1024, 0.5); % Añadir parámetro de simetría para onda triangular
            plot(i, tri, '-b');
            grid on;
        case 4
            i = 1:1:1024;
            rect = amplitud * square(2 * pi * frecuencia * i / 1024);
            plot(i, rect, '-g');
            grid on;
        case 5
            surf(peaks);
    end
end

function FileMenu_Callback(hObject, eventdata, handles)
    % Callback para el menú de archivo
end

function OpenMenuItem_Callback(hObject, eventdata, handles)
    % Callback para el ítem del menú de abrir
    % Abre un cuadro de diálogo para seleccionar y abrir un archivo .fig
    file = uigetfile('*.fig');
    if ~isequal(file, 0)
        open(file);
    end
end

function PrintMenuItem_Callback(hObject, eventdata, handles)
    % Callback para el ítem del menú de imprimir
    % Abre el cuadro de diálogo de impresión
    printdlg(handles.figure1)
end

function CloseMenuItem_Callback(hObject, eventdata, handles)
    % Callback para el ítem del menú de cerrar
    % Pregunta al usuario para confirmar y cierra la figura
    selection = questdlg(['Cerrar ' get(handles.figure1,'Name') '?'],...
                         ['Cerrar ' get(handles.figure1,'Name') '...'],...
                         'Sí', 'No', 'Sí');
    if strcmp(selection, 'No')
        return;
    end
    delete(handles.figure1)
end

function Menu1_Callback(hObject, eventdata, handles)
    % Callback para el cambio de selección del menú desplegable
end

function Menu1_CreateFcn(hObject, eventdata, handles)
    % Se llama durante la creación del objeto, después de establecer todas las propiedades
    % Establecer el color de fondo y inicializar los elementos del menú desplegable
    if ispc && isequal(get(hObject, 'BackgroundColor'), get(0, 'defaultUicontrolBackgroundColor'))
         set(hObject, 'BackgroundColor', 'white');
    end
    set(hObject, 'String', {'Graficar Seno', 'Graficar Coseno', 'Graficar Triangular', 'Graficar Rectangular'});
end

function editAmplitud_Callback(hObject, eventdata, handles)
    % Callback para la caja de edición de amplitud
end

function editAmplitud_CreateFcn(hObject, eventdata, handles)
    % Se llama durante la creación del objeto, después de establecer todas las propiedades
    % Hint: edit controls usually have a white background on Windows.
    %       See ISPC and COMPUTER.
    if ispc && isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
        set(hObject,'BackgroundColor','white');
    end
end

function editFrecuencia_Callback(hObject, eventdata, handles)
    % Callback para la caja de edición de frecuencia
end

function editFrecuencia_CreateFcn(hObject, eventdata, handles)
    % Se llama durante la creación del objeto, después de establecer todas las propiedades
    % Hint: edit controls usually have a white background on Windows.
    %       See ISPC and COMPUTER.
    if ispc && isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
        set(hObject,'BackgroundColor','white');
    end
end
