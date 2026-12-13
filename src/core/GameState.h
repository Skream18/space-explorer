#pragma once
// =============================================================================
//  GameState - the abstract base class for every screen of the game.
//
//  The game is made of screens: Title, Launch, Flight, Game Over. Each screen
//  is its own class, and they all inherit from GameState.
//
//  OOP ideas shown here:
//   * Abstraction : GameState says WHAT every screen can do (update, draw)
//                   without saying HOW. It cannot be created on its own.
//   * Inheritance : TitleState, FlightState, ... are "kinds of" GameState.
//   * Polymorphism: the GameStateManager only holds a GameState pointer. When it
//                   calls Update() or Draw(), C++ runs the version belonging to
//                   the real screen (thanks to the 'virtual' keyword).
//
//  This arrangement is known as the "State pattern".
// =============================================================================

// Forward declaration: we only need to know that this class exists here,
// not its full contents. This keeps headers light and avoids include loops.
class GameStateManager;

class GameState
{
public:
    // Every screen gets a reference to the manager so it can ask to switch
    // to another screen (for example Title -> Flight when ENTER is pressed).
    explicit GameState(GameStateManager& manager) : m_manager(manager) {}

    // A virtual destructor is required in a base class: it makes sure that
    // deleting a screen through a GameState pointer also runs the derived
    // class's destructor (which frees that screen's resources).
    virtual ~GameState() = default;

    // Screens are not meant to be copied.
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    // Called once when the screen becomes active / stops being active.
    // They do nothing by default; a screen overrides them only if needed.
    virtual void Enter() {}
    virtual void Exit() {}

    // "= 0" makes these PURE virtual: every screen MUST write its own version.
    // That is what makes GameState abstract.
    virtual void Update(float deltaSeconds) = 0;  // game logic, once per frame
    virtual void Draw() const = 0;                // drawing only, changes nothing

    // A short name, printed to the console when screens change.
    virtual const char* Name() const = 0;

protected:
    // 'protected' = usable by derived classes (the screens), hidden from others.
    GameStateManager& Manager() const { return m_manager; }

private:
    GameStateManager& m_manager;
};
